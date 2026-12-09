#include "core/symbols.h"

#include "core/dwarf.h"
#include "core/elf_file.h"
#include "core/error.h"

#include <QCoreApplication>
#include <QHash>

#include <algorithm>
#include <cstring>
#include <map>

namespace rtm {

// ----------------------------------------------------------------------------- Leaf

Value Leaf::decode(const char *data) const
{
    if (isFloat) {
        if (readSize == 4) {
            float f;
            std::memcpy(&f, data, 4);
            return Value::fromFloat(double(f));
        }
        double d;
        std::memcpy(&d, data, 8);
        return Value::fromFloat(d);
    }
    const int n = std::min(readSize, 16);
    unsigned __int128 raw = 0;
    for (int i = n - 1; i >= 0; --i)
        raw = (raw << 8) | quint8(data[i]);
    int width = n * 8;
    if (bitSize) {
        raw = (raw >> bitShift) & ((static_cast<unsigned __int128>(1) << bitSize) - 1);
        width = bitSize;
    }
    if (width > 64)
        width = 64;
    const quint64 v = quint64(raw);
    if (!isSigned)
        return Value::fromUnsigned(v);
    if (width < 64 && ((v >> (width - 1)) & 1))
        return Value::fromSigned(qint64(v | (~quint64(0) << width)));
    return Value::fromSigned(qint64(v));
}

static QString integerText(const Value &value)
{
    return value.kind == Value::Signed ? QString::number(value.i) : QString::number(value.u);
}

QString Leaf::format(const Value &value) const
{
    if (value.isEmpty())
        return QString();
    if (isFloat)
        return QString::number(value.f, 'g', 7);
    if (isPointer)
        return QStringLiteral("0x") + QString::number(value.u, 16).toUpper().rightJustified(readSize * 2, QLatin1Char('0'));
    qint64 key = 0;
    if (enumerators && !enumerators->empty() && value.toInt64(&key)) {
        auto it = enumerators->find(key);
        if (it != enumerators->end())
            return QStringLiteral("%1 (%2)").arg(it->second, integerText(value));
    }
    return integerText(value);
}

// -------------------------------------------------------------------------- VarNode

qint64 VarNode::size() const
{
    if (bitSize)
        return (bitShift + bitSize + 7) / 8;
    return type->size;
}

QString VarNode::typeLabel() const
{
    if (bitSize)
        return QStringLiteral("%1 : %2").arg(type->name).arg(bitSize);
    return type->name;
}

bool VarNode::hasChildren() const
{
    const TypeInfo &t = *type;
    if (t.kind == TypeKind::Struct || t.kind == TypeKind::Union)
        return !t.members.empty();
    if (t.kind == TypeKind::Array)
        return !t.dims.empty() && t.dims[0] > 0 && t.element && t.element->size > 0;
    return false;
}

qint64 VarNode::arrayLength() const
{
    return type->kind == TypeKind::Array && !type->dims.empty() ? type->dims[0] : 0;
}

std::vector<VarNode> VarNode::children() const
{
    std::vector<VarNode> out;
    const TypeInfo &t = *type;
    if (t.kind == TypeKind::Struct || t.kind == TypeKind::Union) {
        out.reserve(t.members.size());
        for (const Member &m : t.members) {
            VarNode c;
            c.name = m.anonymous ? QCoreApplication::translate("Elf", "<anonymous>") : m.name;
            c.path = m.anonymous ? path : path + QLatin1Char('.') + m.name;
            c.address = address + quint64(m.offset);
            c.type = m.type;
            c.file = file;
            c.bitShift = m.bitShift;
            c.bitSize = m.bitSize;
            c.anonymous = m.anonymous;
            out.push_back(std::move(c));
        }
        return out;
    }
    if (t.kind == TypeKind::Array && hasChildren()) {
        TypePtr sub;
        if (t.dims.size() > 1) {
            sub = std::make_shared<TypeInfo>();
            sub->kind = TypeKind::Array;
            sub->element = t.element;
            sub->dims.assign(t.dims.begin() + 1, t.dims.end());
            qint64 count = 1;
            QString name = t.element->name;
            for (qint64 d : sub->dims) {
                count *= d;
                name += QStringLiteral("[%1]").arg(d);
            }
            sub->name = name;
            sub->size = t.element->size * count;
        } else {
            sub = t.element;
        }
        const qint64 n = std::min<qint64>(t.dims[0], MAX_ARRAY_CHILDREN);
        out.reserve(size_t(n));
        for (qint64 i = 0; i < n; ++i) {
            VarNode c;
            c.name = QStringLiteral("[%1]").arg(i);
            c.path = path + c.name;
            c.address = address + quint64(i * sub->size);
            c.type = sub;
            c.file = file;
            out.push_back(std::move(c));
        }
    }
    return out;
}

std::optional<Leaf> VarNode::toLeaf() const
{
    const TypeInfo &t = *type;
    Leaf leaf;
    leaf.path = path;
    leaf.address = address;
    leaf.typeName = typeLabel();
    auto validSize = [](qint64 s) { return s == 1 || s == 2 || s == 4 || s == 8; };

    if (bitSize) {
        if ((t.kind != TypeKind::Base && t.kind != TypeKind::Enum) || t.encoding == ate::Float)
            return std::nullopt;
        leaf.readSize = int(size());
        leaf.isSigned = t.kind == TypeKind::Enum ? t.isSigned : ate::isSigned(t.encoding);
        leaf.bitShift = bitShift;
        leaf.bitSize = bitSize;
        leaf.enumerators = t.enumerators;
        return leaf;
    }
    if (t.kind == TypeKind::Base) {
        if (t.encoding == ate::Float) {
            if (t.size != 4 && t.size != 8)
                return std::nullopt;
            leaf.readSize = int(t.size);
            leaf.isFloat = true;
            return leaf;
        }
        if (!validSize(t.size))
            return std::nullopt;
        leaf.readSize = int(t.size);
        leaf.isSigned = ate::isSigned(t.encoding);
        return leaf;
    }
    if (t.kind == TypeKind::Enum && validSize(t.size)) {
        leaf.readSize = int(t.size);
        leaf.isSigned = t.isSigned;
        leaf.enumerators = t.enumerators;
        return leaf;
    }
    if (t.kind == TypeKind::Pointer && (t.size == 2 || t.size == 4 || t.size == 8)) {
        leaf.readSize = int(t.size);
        leaf.isPointer = true;
        return leaf;
    }
    return std::nullopt;
}

// ----------------------------------------------------------------------- ElfSymbols

static bool continuesPath(const QString &path, const QString &prefix)
{
    if (path.size() <= prefix.size() || !path.startsWith(prefix))
        return false;
    const QChar next = path.at(prefix.size());
    return next == QLatin1Char('.') || next == QLatin1Char('[');
}

static std::optional<VarNode> findBelow(const VarNode &node, const QString &path)
{
    for (const VarNode &child : node.children()) {
        if (child.path == path && !child.anonymous)
            return child;
        const bool descend = child.anonymous ? path.startsWith(child.path) : continuesPath(path, child.path);
        if (descend) {
            if (auto found = findBelow(child, path))
                return found;
        }
    }
    return std::nullopt;
}

std::optional<VarNode> ElfSymbols::find(const QString &p) const
{
    for (const VarNode &top : variables) {
        if (p == top.path)
            return top;
        if (continuesPath(p, top.path)) {
            if (auto found = findBelow(top, p))
                return found;
        }
    }
    return std::nullopt;
}

// --------------------------------------------------------------------------- loader

namespace {

using dw::DieRef;

bool isQualifier(quint32 tag)
{
    return tag == dw::TAG_const_type || tag == dw::TAG_volatile_type || tag == dw::TAG_restrict_type
        || tag == dw::TAG_atomic_type || tag == dw::TAG_immutable_type || tag == dw::TAG_packed_type;
}

QString qualifierPrefix(quint32 tag)
{
    switch (tag) {
    case dw::TAG_const_type: return QStringLiteral("const ");
    case dw::TAG_volatile_type: return QStringLiteral("volatile ");
    case dw::TAG_atomic_type: return QStringLiteral("_Atomic ");
    default: return QString();
    }
}

bool isAggregate(quint32 tag)
{
    return tag == dw::TAG_structure_type || tag == dw::TAG_class_type || tag == dw::TAG_union_type;
}

QString aggregateKeyword(quint32 tag)
{
    switch (tag) {
    case dw::TAG_structure_type: return QStringLiteral("struct");
    case dw::TAG_class_type: return QStringLiteral("class");
    case dw::TAG_union_type: return QStringLiteral("union");
    default: return QStringLiteral("enum");
    }
}

bool isPointerTag(quint32 tag)
{
    return tag == dw::TAG_pointer_type || tag == dw::TAG_reference_type || tag == dw::TAG_rvalue_reference_type;
}

QString baseName(const QString &path)
{
    const int cut = std::max(path.lastIndexOf(QLatin1Char('/')), path.lastIndexOf(QLatin1Char('\\')));
    return cut >= 0 ? path.mid(cut + 1) : path;
}

class Loader {
public:
    explicit Loader(const dw::DwarfInfo &d) : m_d(d) {}

    void setRanges(std::vector<std::pair<quint64, quint64>> ranges) { m_ranges = std::move(ranges); }

    void collect(DieRef parent, const QString &scope, const QString &cuFile)
    {
        for (DieRef die = m_d.firstChild(parent); die; die = m_d.nextSibling(die)) {
            const quint32 tag = die.tag();
            if (tag == dw::TAG_variable) {
                if (auto node = variable(die, scope, cuFile)) {
                    auto key = std::make_pair(node->path, node->address);
                    if (m_index.find(key) == m_index.end()) {
                        m_index.emplace(key, m_found.size());
                        m_found.push_back(std::move(*node));
                    }
                }
            } else if (tag == dw::TAG_subprogram || tag == dw::TAG_lexical_block || tag == dw::TAG_namespace) {
                QString inner = scope;
                if (tag != dw::TAG_lexical_block) {
                    const QString name = m_d.strAttr(origin(die), dw::AT_name);
                    if (!name.isEmpty())
                        inner = scope + name + QStringLiteral("::");
                }
                collect(die, inner, cuFile);
            }
        }
    }

    std::vector<VarNode> takeFound() { return std::move(m_found); }

private:
    // ---------------------------------------------------------------- types
    DieRef target(DieRef die) const
    {
        if (!m_d.has(die, dw::AT_type))
            return DieRef();
        return m_d.refAttr(die, dw::AT_type);
    }

    TypePtr voidType() const
    {
        auto t = std::make_shared<TypeInfo>();
        t->kind = TypeKind::Void;
        t->name = QStringLiteral("void");
        return t;
    }

    TypePtr typeOf(DieRef die)
    {
        const DieRef t = target(die);
        return t ? parse(t) : voidType();
    }

    QString nameOf(DieRef die, int depth) const
    {
        if (!die)
            return QStringLiteral("void");
        if (depth > 10)
            return QStringLiteral("...");
        const quint32 tag = die.tag();
        const QString name = m_d.strAttr(die, dw::AT_name);
        if (tag == dw::TAG_base_type || tag == dw::TAG_typedef || tag == dw::TAG_unspecified_type)
            return name.isEmpty() ? QStringLiteral("?") : name;
        if (isAggregate(tag) || tag == dw::TAG_enumeration_type) {
            const QString kw = aggregateKeyword(tag);
            return name.isEmpty() ? kw + QStringLiteral(" {...}") : kw + QLatin1Char(' ') + name;
        }
        if (isPointerTag(tag)) {
            const QChar mark = tag == dw::TAG_pointer_type ? QLatin1Char('*') : QLatin1Char('&');
            return nameOf(target(die), depth + 1) + mark;
        }
        if (isQualifier(tag)) {
            const QString prefix = qualifierPrefix(tag);
            const QString inner = nameOf(target(die), depth + 1);
            // const arrays carry the qualifier on both the array and its elements
            if (!prefix.isEmpty() && inner.endsWith(QLatin1Char(']'))
                && inner.section(QLatin1Char('['), 0, 0).contains(prefix))
                return inner;
            return prefix + inner;
        }
        if (tag == dw::TAG_array_type) {
            QString dims;
            for (qint64 d : dimsOf(die))
                dims += d ? QStringLiteral("[%1]").arg(d) : QStringLiteral("[]");
            return nameOf(target(die), depth + 1) + dims;
        }
        if (tag == dw::TAG_subroutine_type)
            return QStringLiteral("function");
        return name.isEmpty() ? dw::tagName(tag) : name;
    }

    std::vector<qint64> dimsOf(DieRef die) const
    {
        std::vector<qint64> dims;
        for (DieRef sub = m_d.firstChild(die); sub; sub = m_d.nextSibling(sub)) {
            const quint32 tag = sub.tag();
            if (tag != dw::TAG_subrange_type && tag != dw::TAG_enumeration_type)
                continue;
            qint64 count = 0;
            if (auto c = m_d.intAttr(sub, dw::AT_count)) {
                count = *c;
            } else {
                const auto upper = m_d.intAttr(sub, dw::AT_upper_bound);
                const qint64 lower = m_d.intAttr(sub, dw::AT_lower_bound).value_or(0);
                // Flexible arrays have no upper bound; some compilers write -1 / 0xFFFFFFFF.
                count = upper && *upper < 0x7FFFFFFF ? *upper - lower + 1 : 0;
            }
            dims.push_back(std::max<qint64>(count, 0));
        }
        return dims;
    }

    TypePtr parse(DieRef die)
    {
        const quint64 key = die.offset();
        auto cached = m_cache.find(key);
        if (cached != m_cache.end())
            return cached->second;
        if (m_depth > 200) { // broken (circular) type chain
            auto t = std::make_shared<TypeInfo>();
            t->name = QStringLiteral("...");
            return t;
        }
        struct DepthGuard {
            int &d;
            explicit DepthGuard(int &x) : d(x) { ++d; }
            ~DepthGuard() { --d; }
        } guard(m_depth);

        const quint32 tag = die.tag();
        const QString name = nameOf(die, 0);
        const qint64 size = m_d.intAttr(die, dw::AT_byte_size).value_or(0);
        TypePtr info;

        if (tag == dw::TAG_typedef || isQualifier(tag)) {
            const TypePtr inner = typeOf(die);
            info = std::make_shared<TypeInfo>(*inner);
            info->name = name;
        } else if (tag == dw::TAG_base_type) {
            info = std::make_shared<TypeInfo>();
            info->kind = TypeKind::Base;
            info->name = name;
            info->size = size;
            info->encoding = int(m_d.intAttr(die, dw::AT_encoding).value_or(0));
        } else if (tag == dw::TAG_enumeration_type) {
            info = parseEnum(die, name, size);
        } else if (isPointerTag(tag)) {
            info = std::make_shared<TypeInfo>();
            info->kind = TypeKind::Pointer;
            info->name = name;
            info->size = size ? size : die.unit->addrSize;
        } else if (isAggregate(tag)) {
            info = std::make_shared<TypeInfo>();
            info->kind = tag == dw::TAG_union_type ? TypeKind::Union : TypeKind::Struct;
            info->name = name;
            info->size = size;
            m_cache[key] = info; // before members, in case of self references
            parseMembers(die, *info);
        } else if (tag == dw::TAG_array_type) {
            info = std::make_shared<TypeInfo>();
            info->kind = TypeKind::Array;
            info->name = name;
            info->element = typeOf(die);
            info->dims = dimsOf(die);
            qint64 count = 1;
            for (qint64 d : info->dims)
                count *= d;
            info->size = size ? size : info->element->size * count;
        } else if (tag == dw::TAG_subroutine_type) {
            info = std::make_shared<TypeInfo>();
            info->kind = TypeKind::Func;
            info->name = name;
        } else {
            info = std::make_shared<TypeInfo>();
            info->kind = TypeKind::Unknown;
            info->name = name;
            info->size = size;
        }
        m_cache[key] = info;
        return info;
    }

    TypePtr parseEnum(DieRef die, const QString &name, qint64 size)
    {
        std::vector<std::pair<qint64, QString>> values;
        for (DieRef child = m_d.firstChild(die); child; child = m_d.nextSibling(child)) {
            if (child.tag() != dw::TAG_enumerator)
                continue;
            if (auto v = m_d.intAttr(child, dw::AT_const_value)) {
                QString n = m_d.strAttr(child, dw::AT_name);
                values.emplace_back(*v, n.isEmpty() ? QStringLiteral("?") : n);
            }
        }
        bool isSigned = false;
        const DieRef underlying = target(die);
        if (underlying) {
            const TypePtr base = parse(underlying);
            isSigned = base->kind == TypeKind::Base && ate::isSigned(base->encoding);
            if (!size)
                size = base->size;
        } else {
            isSigned = std::any_of(values.begin(), values.end(), [](const auto &p) { return p.first < 0; });
        }
        // DWARF stores the raw value; turn e.g. 0xFF into -1 for signed enums of size 1.
        auto map = std::make_shared<EnumMap>();
        const qint64 bits = size * 8;
        for (auto &[v, n] : values) {
            qint64 key = v;
            if (isSigned && size && bits < 64 && key > 0 && ((key >> (bits - 1)) & 1))
                key -= qint64(1) << bits;
            (*map)[key] = n;
        }
        auto info = std::make_shared<TypeInfo>();
        info->kind = TypeKind::Enum;
        info->name = name;
        info->size = size;
        info->isSigned = isSigned;
        info->enumerators = map;
        return info;
    }

    void parseMembers(DieRef die, TypeInfo &info)
    {
        for (DieRef child = m_d.firstChild(die); child; child = m_d.nextSibling(child)) {
            if (child.tag() != dw::TAG_member)
                continue;
            if (m_d.has(child, dw::AT_external) || m_d.has(child, dw::AT_declaration))
                continue; // C++ static data member: lives elsewhere
            Member m;
            m.type = typeOf(child);
            m.name = m_d.strAttr(child, dw::AT_name);
            m.anonymous = m.name.isNull();
            m.offset = memberOffset(child);
            m.bitSize = int(m_d.intAttr(child, dw::AT_bit_size).value_or(0));
            if (m.bitSize) {
                std::optional<qint64> dataBitOffset = m_d.intAttr(child, dw::AT_data_bit_offset);
                if (!dataBitOffset) {
                    // DWARF 2/3 style: bit_offset counts from the MSB of the storage unit.
                    const qint64 storage = m_d.intAttr(child, dw::AT_byte_size).value_or(m.type->size);
                    const qint64 bitOffset = m_d.intAttr(child, dw::AT_bit_offset).value_or(0);
                    dataBitOffset = m.offset * 8 + storage * 8 - bitOffset - m.bitSize;
                }
                qint64 q = *dataBitOffset / 8;
                qint64 r = *dataBitOffset % 8;
                if (r < 0) { // floor division, as in Python
                    r += 8;
                    --q;
                }
                m.offset = q;
                m.bitShift = int(r);
            }
            info.members.push_back(std::move(m));
        }
    }

    qint64 memberOffset(DieRef die) const
    {
        dw::Attr a;
        if (!m_d.attr(die, dw::AT_data_member_location, &a))
            return 0;
        if (a.cls == dw::Attr::Constant)
            return qint64(a.u);
        if (a.cls == dw::Attr::SignedConstant)
            return a.s;
        if (a.cls == dw::Attr::Block && a.blockLen > 1 && a.block[0] == dw::OP_plus_uconst) {
            quint64 result = 0;
            int shift = 0;
            for (quint64 i = 1; i < a.blockLen; ++i) {
                const quint8 b = a.block[i];
                if (shift < 64)
                    result |= quint64(b & 0x7F) << shift;
                shift += 7;
                if (!(b & 0x80))
                    break;
            }
            return qint64(result);
        }
        return 0;
    }

    // ------------------------------------------------------------ variables
    // The DIE that holds name/type: DW_AT_specification or DW_AT_abstract_origin, if any.
    DieRef origin(DieRef die, int depth = 0) const
    {
        if (depth > 16)
            return die;
        for (quint32 at : {quint32(dw::AT_specification), quint32(dw::AT_abstract_origin)}) {
            if (!m_d.has(die, at))
                continue;
            const DieRef t = m_d.refAttr(die, at);
            if (t)
                return t != die ? origin(t, depth + 1) : t;
        }
        return die;
    }

    bool mapped(quint64 address, qint64 size) const
    {
        const quint64 n = quint64(std::max<qint64>(size, 1));
        for (const auto &[lo, hi] : m_ranges)
            if (lo <= address && address + n <= hi)
                return true;
        return false;
    }

    std::optional<VarNode> variable(DieRef die, const QString &scope, const QString &cuFile)
    {
        dw::Attr loc;
        if (!m_d.attr(die, dw::AT_location, &loc) || loc.cls != dw::Attr::Block || loc.blockLen == 0)
            return std::nullopt; // extern declaration, register/stack variable or location list
        const quint8 addrSize = die.unit->addrSize;
        quint64 address = 0;
        const quint8 op = loc.block[0];
        if (op == dw::OP_addr && loc.blockLen == 1u + addrSize) {
            for (int i = addrSize - 1; i >= 0; --i)
                address = (address << 8) | loc.block[1 + i];
        } else if (op == dw::OP_addrx || op == dw::OP_GNU_addr_index) {
            quint64 index = 0;
            int shift = 0;
            quint64 i = 1;
            for (; i < loc.blockLen; ++i) {
                const quint8 b = loc.block[i];
                index |= quint64(b & 0x7F) << shift;
                shift += 7;
                if (!(b & 0x80))
                    break;
            }
            if (i + 1 != loc.blockLen || !m_d.indexedAddress(*die.unit, index, &address))
                return std::nullopt;
        } else {
            return std::nullopt; // not a plain static address (e.g. thread local)
        }

        const DieRef org = origin(die);
        QString name = m_d.strAttr(die, dw::AT_name);
        if (name.isEmpty())
            name = m_d.strAttr(org, dw::AT_name);
        if (name.isEmpty())
            return std::nullopt;
        const DieRef typeDie = m_d.has(die, dw::AT_type) ? die : org;
        const TypePtr vtype = typeOf(typeDie);
        if (vtype->kind == TypeKind::Void || vtype->kind == TypeKind::Func)
            return std::nullopt;
        if (!mapped(address, vtype->size))
            return std::nullopt; // removed by the linker (--gc-sections) or not in any loaded section

        if (org != die && scope.isEmpty()) {
            const DieRef owner = m_d.parent(org);
            if (owner
                && (owner.tag() == dw::TAG_structure_type || owner.tag() == dw::TAG_class_type
                    || owner.tag() == dw::TAG_namespace)) {
                const QString ownerName = m_d.strAttr(owner, dw::AT_name);
                if (!ownerName.isEmpty())
                    name = ownerName + QStringLiteral("::") + name;
            }
        }
        VarNode node;
        node.path = scope + name;
        node.name = node.path;
        node.address = address;
        node.type = vtype;
        node.file = cuFile;
        return node;
    }

    const dw::DwarfInfo &m_d;
    std::unordered_map<quint64, TypePtr> m_cache;
    std::vector<std::pair<quint64, quint64>> m_ranges;
    std::map<std::pair<QString, quint64>, size_t> m_index;
    std::vector<VarNode> m_found;
    int m_depth = 0;
};

void makePathsUnique(std::vector<VarNode> &variables)
{
    QHash<QString, std::vector<size_t>> byPath;
    for (size_t i = 0; i < variables.size(); ++i)
        byPath[variables[i].path].push_back(i);
    for (auto it = byPath.cbegin(); it != byPath.cend(); ++it) {
        if (it.value().size() < 2)
            continue;
        for (size_t i : it.value())
            variables[i].path = variables[i].file + QStringLiteral("::") + variables[i].path;
    }
    QHash<QString, int> seen;
    for (const VarNode &v : variables)
        ++seen[v.path];
    for (VarNode &v : variables) {
        if (seen.value(v.path) > 1)
            v.path += QStringLiteral("@0x") + QString::number(v.address, 16).toUpper().rightJustified(8, QLatin1Char('0'));
    }
    for (VarNode &v : variables)
        v.name = v.path;
}

} // namespace

std::shared_ptr<ElfSymbols> loadElf(const QString &path, const LoadProgress &progress)
{
    ElfFile elf;
    elf.load(path);
    if (!elf.section(QStringLiteral(".debug_info")))
        throw ElfError(QCoreApplication::translate("Elf", "The ELF file has no debug (DWARF) information. "
                                                          "Build the project with -g."));

    std::vector<std::pair<quint64, quint64>> ranges;
    for (const ElfSection &s : elf.sections())
        if (s.isAlloc() && s.size > 0)
            ranges.emplace_back(s.addr, s.addr + s.size);

    dw::DwarfInfo dwarf;
    dwarf.load(elf);

    Loader loader(dwarf);
    loader.setRanges(std::move(ranges));
    const auto &units = dwarf.units();
    const int total = int(units.size());
    for (int i = 0; i < total; ++i) {
        const dw::Unit &unit = *units[size_t(i)];
        const DieRef top = dwarf.unitDie(unit);
        if (top)
            loader.collect(top, QString(), baseName(dwarf.strAttr(top, dw::AT_name)));
        if (progress)
            progress(i + 1, total);
    }

    auto symbols = std::make_shared<ElfSymbols>();
    symbols->path = path;
    symbols->variables = loader.takeFound();
    std::vector<VarNode> &vars = symbols->variables;
    std::vector<QString> keys;
    keys.reserve(vars.size());
    std::vector<size_t> order(vars.size());
    for (size_t i = 0; i < vars.size(); ++i) {
        keys.push_back(vars[i].path.toLower());
        order[i] = i;
    }
    std::sort(order.begin(), order.end(), [&](size_t a, size_t b) {
        if (keys[a] != keys[b])
            return keys[a] < keys[b];
        return vars[a].address < vars[b].address;
    });
    std::vector<VarNode> sorted;
    sorted.reserve(vars.size());
    for (size_t i : order)
        sorted.push_back(std::move(vars[i]));
    vars = std::move(sorted);
    makePathsUnique(vars);
    return symbols;
}

} // namespace rtm
