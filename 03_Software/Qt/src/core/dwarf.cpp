#include "core/dwarf.h"

#include "core/elf_file.h"
#include "core/error.h"

#include <QCoreApplication>

#include <algorithm>
#include <cstring>

namespace rtm {
namespace dw {

namespace {

enum Form : quint32 {
    FORM_addr = 0x01,
    FORM_block2 = 0x03,
    FORM_block4 = 0x04,
    FORM_data2 = 0x05,
    FORM_data4 = 0x06,
    FORM_data8 = 0x07,
    FORM_string = 0x08,
    FORM_block = 0x09,
    FORM_block1 = 0x0a,
    FORM_data1 = 0x0b,
    FORM_flag = 0x0c,
    FORM_sdata = 0x0d,
    FORM_strp = 0x0e,
    FORM_udata = 0x0f,
    FORM_ref_addr = 0x10,
    FORM_ref1 = 0x11,
    FORM_ref2 = 0x12,
    FORM_ref4 = 0x13,
    FORM_ref8 = 0x14,
    FORM_ref_udata = 0x15,
    FORM_indirect = 0x16,
    FORM_sec_offset = 0x17,
    FORM_exprloc = 0x18,
    FORM_flag_present = 0x19,
    FORM_strx = 0x1a,
    FORM_addrx = 0x1b,
    FORM_ref_sup4 = 0x1c,
    FORM_strp_sup = 0x1d,
    FORM_data16 = 0x1e,
    FORM_line_strp = 0x1f,
    FORM_ref_sig8 = 0x20,
    FORM_implicit_const = 0x21,
    FORM_loclistx = 0x22,
    FORM_rnglistx = 0x23,
    FORM_ref_sup8 = 0x24,
    FORM_strx1 = 0x25,
    FORM_strx2 = 0x26,
    FORM_strx3 = 0x27,
    FORM_strx4 = 0x28,
    FORM_addrx1 = 0x29,
    FORM_addrx2 = 0x2a,
    FORM_addrx3 = 0x2b,
    FORM_addrx4 = 0x2c,
    FORM_GNU_addr_index = 0x1f01,
    FORM_GNU_str_index = 0x1f02,
    FORM_GNU_ref_alt = 0x1f20,
    FORM_GNU_strp_alt = 0x1f21,
};

[[noreturn]] void corrupt(const char *section)
{
    throw ElfError(QCoreApplication::translate("Elf", "The DWARF data is corrupt (%1).").arg(QLatin1String(section)));
}

} // namespace

// Little-endian reader over one section, with bounds checks.
class Cursor {
public:
    Cursor(const QByteArray &data, quint64 pos, const char *section)
        : m_begin(reinterpret_cast<const quint8 *>(data.constData())),
          m_end(m_begin + data.size()),
          m_section(section)
    {
        if (pos > quint64(data.size()))
            corrupt(m_section);
        m_p = m_begin + pos;
    }

    quint64 pos() const { return quint64(m_p - m_begin); }
    bool atEnd() const { return m_p >= m_end; }

    const quint8 *take(quint64 n)
    {
        if (n > quint64(m_end - m_p))
            corrupt(m_section);
        const quint8 *p = m_p;
        m_p += n;
        return p;
    }
    quint64 sized(int n)
    {
        const quint8 *p = take(quint64(n));
        quint64 v = 0;
        for (int i = n - 1; i >= 0; --i)
            v = (v << 8) | p[i];
        return v;
    }
    quint8 u8() { return *take(1); }
    quint16 u16() { return quint16(sized(2)); }
    quint32 u32() { return quint32(sized(4)); }
    quint64 u64() { return sized(8); }
    quint64 offset(bool dwarf64) { return dwarf64 ? u64() : u32(); }

    quint64 uleb()
    {
        quint64 result = 0;
        int shift = 0;
        for (;;) {
            const quint8 b = u8();
            if (shift < 64)
                result |= quint64(b & 0x7F) << shift;
            shift += 7;
            if (!(b & 0x80))
                return result;
        }
    }
    qint64 sleb()
    {
        quint64 result = 0;
        int shift = 0;
        quint8 b = 0;
        do {
            b = u8();
            if (shift < 64)
                result |= quint64(b & 0x7F) << shift;
            shift += 7;
        } while (b & 0x80);
        if (shift < 64 && (b & 0x40))
            result |= ~quint64(0) << shift;
        return qint64(result);
    }
    const char *cstr()
    {
        const quint8 *start = m_p;
        const void *nul = std::memchr(m_p, 0, size_t(m_end - m_p));
        if (!nul)
            corrupt(m_section);
        m_p = static_cast<const quint8 *>(nul) + 1;
        return reinterpret_cast<const char *>(start);
    }

private:
    const quint8 *m_begin;
    const quint8 *m_end;
    const quint8 *m_p = nullptr;
    const char *m_section;
};

QString tagName(quint32 tag)
{
    static const struct {
        quint32 tag;
        const char *name;
    } names[] = {
        {0x01, "array_type"}, {0x02, "class_type"}, {0x03, "entry_point"},
        {0x04, "enumeration_type"}, {0x05, "formal_parameter"}, {0x08, "imported_declaration"},
        {0x0a, "label"}, {0x0b, "lexical_block"}, {0x0d, "member"}, {0x0f, "pointer_type"},
        {0x10, "reference_type"}, {0x11, "compile_unit"}, {0x12, "string_type"},
        {0x13, "structure_type"}, {0x15, "subroutine_type"}, {0x16, "typedef"},
        {0x17, "union_type"}, {0x18, "unspecified_parameters"}, {0x19, "variant"},
        {0x1a, "common_block"}, {0x1b, "common_inclusion"}, {0x1c, "inheritance"},
        {0x1d, "inlined_subroutine"}, {0x1e, "module"}, {0x1f, "ptr_to_member_type"},
        {0x20, "set_type"}, {0x21, "subrange_type"}, {0x22, "with_stmt"},
        {0x23, "access_declaration"}, {0x24, "base_type"}, {0x25, "catch_block"},
        {0x26, "const_type"}, {0x27, "constant"}, {0x28, "enumerator"}, {0x29, "file_type"},
        {0x2a, "friend"}, {0x2b, "namelist"}, {0x2c, "namelist_item"}, {0x2d, "packed_type"},
        {0x2e, "subprogram"}, {0x2f, "template_type_parameter"},
        {0x30, "template_value_parameter"}, {0x31, "thrown_type"}, {0x32, "try_block"},
        {0x33, "variant_part"}, {0x34, "variable"}, {0x35, "volatile_type"},
        {0x36, "dwarf_procedure"}, {0x37, "restrict_type"}, {0x38, "interface_type"},
        {0x39, "namespace"}, {0x3a, "imported_module"}, {0x3b, "unspecified_type"},
        {0x3c, "partial_unit"}, {0x3d, "imported_unit"}, {0x3f, "condition"},
        {0x40, "shared_type"}, {0x41, "type_unit"}, {0x42, "rvalue_reference_type"},
        {0x43, "template_alias"}, {0x44, "coarray_type"}, {0x45, "generic_subrange"},
        {0x46, "dynamic_type"}, {0x47, "atomic_type"}, {0x48, "call_site"},
        {0x49, "call_site_parameter"}, {0x4a, "skeleton_unit"}, {0x4b, "immutable_type"},
        {0x4106, "GNU_template_template_param"}, {0x4107, "GNU_template_parameter_pack"},
        {0x4108, "GNU_formal_parameter_pack"}, {0x4109, "GNU_call_site"},
        {0x410a, "GNU_call_site_parameter"},
    };
    for (const auto &n : names)
        if (n.tag == tag)
            return QString::fromLatin1(n.name);
    return QStringLiteral("tag_0x%1").arg(tag, 0, 16);
}

const Abbrev *AbbrevTable::find(quint64 code) const
{
    if (code < dense.size() && dense[size_t(code)].tag != 0)
        return &dense[size_t(code)];
    auto it = sparse.find(code);
    return it == sparse.end() ? nullptr : &it->second;
}

void DwarfInfo::load(const ElfFile &elf)
{
    m_info = elf.sectionData(QStringLiteral(".debug_info"));
    m_abbrev = elf.sectionData(QStringLiteral(".debug_abbrev"));
    m_str = elf.sectionData(QStringLiteral(".debug_str"));
    m_lineStr = elf.sectionData(QStringLiteral(".debug_line_str"));
    m_strOffsets = elf.sectionData(QStringLiteral(".debug_str_offsets"));
    m_addr = elf.sectionData(QStringLiteral(".debug_addr"));
    m_abbrevTables.clear();
    m_units.clear();
    parseUnits();
}

const AbbrevTable *DwarfInfo::abbrevTable(quint64 offset)
{
    auto found = m_abbrevTables.find(offset);
    if (found != m_abbrevTables.end())
        return found->second.get();

    auto table = std::make_unique<AbbrevTable>();
    Cursor c(m_abbrev, offset, ".debug_abbrev");
    while (!c.atEnd()) {
        const quint64 code = c.uleb();
        if (code == 0)
            break;
        Abbrev a;
        a.tag = quint32(c.uleb());
        a.hasChildren = c.u8() != 0;
        for (;;) {
            AttrSpec spec;
            spec.name = quint32(c.uleb());
            spec.form = quint32(c.uleb());
            if (spec.name == 0 && spec.form == 0)
                break;
            if (spec.form == FORM_implicit_const)
                spec.implicitConst = c.sleb();
            a.attrs.push_back(spec);
        }
        if (a.tag == 0)
            continue;
        if (code < 65536) {
            if (code >= table->dense.size())
                table->dense.resize(size_t(code) + 1);
            table->dense[size_t(code)] = std::move(a);
        } else {
            table->sparse[code] = std::move(a);
        }
    }
    const AbbrevTable *result = table.get();
    m_abbrevTables.emplace(offset, std::move(table));
    return result;
}

void DwarfInfo::parseUnits()
{
    const quint64 size = quint64(m_info.size());
    quint64 off = 0;
    while (off + 11 <= size) {
        Cursor c(m_info, off, ".debug_info");
        const quint32 len32 = c.u32();
        bool dwarf64 = false;
        quint64 length = len32;
        if (len32 == 0xFFFFFFFFu) {
            dwarf64 = true;
            length = c.u64();
        } else if (len32 >= 0xFFFFFFF0u) {
            corrupt(".debug_info");
        }
        const quint64 end = c.pos() + length;
        if (end > size)
            corrupt(".debug_info");

        auto unit = std::make_unique<Unit>();
        unit->offset = off;
        unit->end = end;
        unit->dwarf64 = dwarf64;
        unit->version = c.u16();
        unit->strOffsetsBase = dwarf64 ? 16 : 8;
        unit->addrBase = dwarf64 ? 16 : 8;
        quint64 abbrevOffset = 0;
        if (unit->version == 5) {
            const quint8 unitType = c.u8();
            unit->addrSize = c.u8();
            abbrevOffset = c.offset(dwarf64);
            if (unitType == 4 || unitType == 5) { // skeleton, split_compile: dwo_id
                c.u64();
            } else if (unitType == 2 || unitType == 6) { // type units: signature, type offset
                c.u64();
                c.offset(dwarf64);
            }
        } else if (unit->version >= 2 && unit->version <= 4) {
            abbrevOffset = c.offset(dwarf64);
            unit->addrSize = c.u8();
        } else {
            off = end; // unknown version: skip the unit
            continue;
        }
        if (unit->addrSize != 2 && unit->addrSize != 4 && unit->addrSize != 8)
            corrupt(".debug_info");
        unit->abbrevs = abbrevTable(abbrevOffset);

        // DIEs: a flat list linked as a tree.
        struct Level {
            qint32 parent;
            qint32 lastChild;
        };
        std::vector<Level> stack;
        qint32 lastTop = -1;
        std::vector<Die> &dies = unit->dies;
        while (c.pos() < end) {
            const quint64 dieOffset = c.pos();
            const quint64 code = c.uleb();
            if (code == 0) {
                if (!stack.empty())
                    stack.pop_back();
                continue;
            }
            const Abbrev *abbrev = unit->abbrevs->find(code);
            if (!abbrev)
                corrupt(".debug_abbrev");
            const qint32 index = qint32(dies.size());
            Die die;
            die.offset = dieOffset;
            die.abbrev = abbrev;
            if (stack.empty()) {
                if (lastTop >= 0)
                    dies[size_t(lastTop)].nextSibling = index;
                lastTop = index;
            } else {
                Level &level = stack.back();
                die.parent = level.parent;
                if (level.lastChild < 0)
                    dies[size_t(level.parent)].firstChild = index;
                else
                    dies[size_t(level.lastChild)].nextSibling = index;
                level.lastChild = index;
            }
            dies.push_back(die);
            for (const AttrSpec &spec : abbrev->attrs)
                decodeForm(spec.form, spec.implicitConst, c, *unit, nullptr);
            if (abbrev->hasChildren)
                stack.push_back({index, -1});
        }

        if (!dies.empty()) {
            const DieRef top{unit.get(), 0};
            Attr a;
            if (attr(top, AT_str_offsets_base, &a) && (a.cls == Attr::SecOffset || a.cls == Attr::Constant))
                unit->strOffsetsBase = a.u;
            if ((attr(top, AT_addr_base, &a) || attr(top, AT_GNU_addr_base, &a))
                && (a.cls == Attr::SecOffset || a.cls == Attr::Constant))
                unit->addrBase = a.u;
        }
        m_units.push_back(std::move(unit));
        off = end;
    }
}

const char *DwarfInfo::stringAt(const QByteArray &section, quint64 offset) const
{
    if (offset >= quint64(section.size()))
        return nullptr;
    const char *start = section.constData() + offset;
    if (!std::memchr(start, 0, size_t(quint64(section.size()) - offset)))
        return nullptr;
    return start;
}

bool DwarfInfo::indexedAddress(const Unit &unit, quint64 index, quint64 *out) const
{
    const quint64 pos = unit.addrBase + index * unit.addrSize;
    if (pos + unit.addrSize > quint64(m_addr.size()))
        return false;
    Cursor c(m_addr, pos, ".debug_addr");
    *out = c.sized(unit.addrSize);
    return true;
}

void DwarfInfo::decodeForm(quint32 form, qint64 implicitConst, Cursor &c, const Unit &u, Attr *out) const
{
    const int offsetSize = u.dwarf64 ? 8 : 4;
    Attr a;
    a.form = form;
    quint64 strIndex = 0;
    bool isStrIndex = false;
    quint64 addrIndex = 0;
    bool isAddrIndex = false;

    auto block = [&](quint64 len) {
        a.cls = Attr::Block;
        a.blockLen = len;
        a.block = c.take(len);
    };

    switch (form) {
    case FORM_addr:
        a.cls = Attr::Address;
        a.u = c.sized(u.addrSize);
        break;
    case FORM_block1: block(c.u8()); break;
    case FORM_block2: block(c.u16()); break;
    case FORM_block4: block(c.u32()); break;
    case FORM_block:
    case FORM_exprloc: block(c.uleb()); break;
    case FORM_data1: a.cls = Attr::Constant; a.u = c.u8(); break;
    case FORM_data2: a.cls = Attr::Constant; a.u = c.u16(); break;
    case FORM_data4: a.cls = Attr::Constant; a.u = c.u32(); break;
    case FORM_data8: a.cls = Attr::Constant; a.u = c.u64(); break;
    case FORM_data16: a.cls = Attr::Other; c.take(16); break;
    case FORM_udata: a.cls = Attr::Constant; a.u = c.uleb(); break;
    case FORM_sdata: a.cls = Attr::SignedConstant; a.s = c.sleb(); break;
    case FORM_implicit_const: a.cls = Attr::SignedConstant; a.s = implicitConst; break;
    case FORM_flag: a.cls = Attr::Flag; a.u = c.u8(); break;
    case FORM_flag_present: a.cls = Attr::Flag; a.u = 1; break;
    case FORM_string:
        a.cls = Attr::String;
        a.str = c.cstr();
        break;
    case FORM_strp:
        a.cls = Attr::String;
        a.u = c.offset(u.dwarf64);
        if (out)
            a.str = stringAt(m_str, a.u);
        break;
    case FORM_line_strp:
        a.cls = Attr::String;
        a.u = c.offset(u.dwarf64);
        if (out)
            a.str = stringAt(m_lineStr, a.u);
        break;
    case FORM_strx:
    case FORM_GNU_str_index: strIndex = c.uleb(); isStrIndex = true; break;
    case FORM_strx1: strIndex = c.u8(); isStrIndex = true; break;
    case FORM_strx2: strIndex = c.u16(); isStrIndex = true; break;
    case FORM_strx3: strIndex = c.sized(3); isStrIndex = true; break;
    case FORM_strx4: strIndex = c.u32(); isStrIndex = true; break;
    case FORM_strp_sup:
    case FORM_GNU_strp_alt: a.cls = Attr::Other; c.offset(u.dwarf64); break;
    case FORM_ref_addr:
        a.cls = Attr::Reference;
        a.u = u.version <= 2 ? c.sized(u.addrSize) : c.offset(u.dwarf64);
        break;
    case FORM_ref1: a.cls = Attr::Reference; a.u = u.offset + c.u8(); break;
    case FORM_ref2: a.cls = Attr::Reference; a.u = u.offset + c.u16(); break;
    case FORM_ref4: a.cls = Attr::Reference; a.u = u.offset + c.u32(); break;
    case FORM_ref8: a.cls = Attr::Reference; a.u = u.offset + c.u64(); break;
    case FORM_ref_udata: a.cls = Attr::Reference; a.u = u.offset + c.uleb(); break;
    case FORM_ref_sig8: a.cls = Attr::Other; c.u64(); break;
    case FORM_ref_sup4: a.cls = Attr::Other; c.u32(); break;
    case FORM_ref_sup8: a.cls = Attr::Other; c.u64(); break;
    case FORM_GNU_ref_alt: a.cls = Attr::Other; c.offset(u.dwarf64); break;
    case FORM_sec_offset: a.cls = Attr::SecOffset; a.u = c.sized(offsetSize); break;
    case FORM_loclistx:
    case FORM_rnglistx: a.cls = Attr::Other; c.uleb(); break;
    case FORM_addrx:
    case FORM_GNU_addr_index: addrIndex = c.uleb(); isAddrIndex = true; break;
    case FORM_addrx1: addrIndex = c.u8(); isAddrIndex = true; break;
    case FORM_addrx2: addrIndex = c.u16(); isAddrIndex = true; break;
    case FORM_addrx3: addrIndex = c.sized(3); isAddrIndex = true; break;
    case FORM_addrx4: addrIndex = c.u32(); isAddrIndex = true; break;
    case FORM_indirect: {
        const quint32 actual = quint32(c.uleb());
        if (actual == FORM_indirect || actual == FORM_implicit_const)
            corrupt(".debug_info");
        decodeForm(actual, 0, c, u, out);
        return;
    }
    default:
        throw ElfError(QCoreApplication::translate("Elf", "Unsupported DWARF form (0x%1).").arg(form, 0, 16));
    }

    if (!out)
        return;
    if (isStrIndex) {
        a.cls = Attr::String;
        const quint64 pos = u.strOffsetsBase + strIndex * quint64(offsetSize);
        if (pos + quint64(offsetSize) <= quint64(m_strOffsets.size())) {
            Cursor sc(m_strOffsets, pos, ".debug_str_offsets");
            a.str = stringAt(m_str, sc.sized(offsetSize));
        }
    } else if (isAddrIndex) {
        a.cls = indexedAddress(u, addrIndex, &a.u) ? Attr::Address : Attr::Other;
    }
    *out = a;
}

bool DwarfInfo::attr(DieRef d, quint32 at, Attr *out) const
{
    if (d.isNull())
        return false;
    const Die &die = d.die();
    Cursor c(m_info, die.offset, ".debug_info");
    c.uleb(); // abbreviation code
    for (const AttrSpec &spec : die.abbrev->attrs) {
        if (spec.name == at) {
            if (out)
                decodeForm(spec.form, spec.implicitConst, c, *d.unit, out);
            return true;
        }
        decodeForm(spec.form, spec.implicitConst, c, *d.unit, nullptr);
    }
    return false;
}

std::optional<qint64> DwarfInfo::intAttr(DieRef d, quint32 at) const
{
    Attr a;
    if (!attr(d, at, &a))
        return std::nullopt;
    if (a.cls == Attr::Constant)
        return qint64(a.u);
    if (a.cls == Attr::SignedConstant)
        return a.s;
    return std::nullopt;
}

QString DwarfInfo::strAttr(DieRef d, quint32 at) const
{
    Attr a;
    if (!attr(d, at, &a) || a.cls != Attr::String || !a.str)
        return QString();
    QString s = QString::fromUtf8(a.str);
    if (s.isNull())
        s = QString(QLatin1String("")); // present but empty
    return s;
}

DieRef DwarfInfo::refAttr(DieRef d, quint32 at) const
{
    Attr a;
    if (!attr(d, at, &a) || a.cls != Attr::Reference)
        return DieRef();
    return dieAt(a.u);
}

DieRef DwarfInfo::parent(DieRef d) const
{
    if (d.isNull() || d.die().parent < 0)
        return DieRef();
    return DieRef{d.unit, d.die().parent};
}

DieRef DwarfInfo::firstChild(DieRef d) const
{
    if (d.isNull() || d.die().firstChild < 0)
        return DieRef();
    return DieRef{d.unit, d.die().firstChild};
}

DieRef DwarfInfo::nextSibling(DieRef d) const
{
    if (d.isNull() || d.die().nextSibling < 0)
        return DieRef();
    return DieRef{d.unit, d.die().nextSibling};
}

DieRef DwarfInfo::dieAt(quint64 offset) const
{
    auto it = std::upper_bound(m_units.begin(), m_units.end(), offset,
                               [](quint64 off, const std::unique_ptr<Unit> &u) { return off < u->offset; });
    if (it == m_units.begin())
        return DieRef();
    const Unit *unit = (it - 1)->get();
    if (offset >= unit->end)
        return DieRef();
    auto die = std::lower_bound(unit->dies.begin(), unit->dies.end(), offset,
                                [](const Die &d, quint64 off) { return d.offset < off; });
    if (die == unit->dies.end() || die->offset != offset)
        return DieRef();
    return DieRef{unit, qint32(die - unit->dies.begin())};
}

} // namespace dw
} // namespace rtm
