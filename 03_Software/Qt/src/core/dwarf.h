#pragma once

#include <QByteArray>
#include <QString>

#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>

namespace rtm {

class ElfFile;

namespace dw {

// Tags, attributes, forms and opcodes used by the parser (DWARF 2..5).
enum Tag : quint32 {
    TAG_array_type = 0x01,
    TAG_class_type = 0x02,
    TAG_enumeration_type = 0x04,
    TAG_lexical_block = 0x0b,
    TAG_member = 0x0d,
    TAG_pointer_type = 0x0f,
    TAG_reference_type = 0x10,
    TAG_compile_unit = 0x11,
    TAG_structure_type = 0x13,
    TAG_subroutine_type = 0x15,
    TAG_typedef = 0x16,
    TAG_union_type = 0x17,
    TAG_subrange_type = 0x21,
    TAG_base_type = 0x24,
    TAG_const_type = 0x26,
    TAG_enumerator = 0x28,
    TAG_subprogram = 0x2e,
    TAG_variable = 0x34,
    TAG_volatile_type = 0x35,
    TAG_restrict_type = 0x37,
    TAG_namespace = 0x39,
    TAG_unspecified_type = 0x3b,
    TAG_rvalue_reference_type = 0x42,
    TAG_atomic_type = 0x47,
    TAG_immutable_type = 0x4b,
    TAG_packed_type = 0x2d,
};

enum At : quint32 {
    AT_location = 0x02,
    AT_name = 0x03,
    AT_byte_size = 0x0b,
    AT_bit_offset = 0x0c,
    AT_bit_size = 0x0d,
    AT_const_value = 0x1c,
    AT_lower_bound = 0x22,
    AT_upper_bound = 0x2f,
    AT_abstract_origin = 0x31,
    AT_count = 0x37,
    AT_data_member_location = 0x38,
    AT_declaration = 0x3c,
    AT_encoding = 0x3e,
    AT_external = 0x3f,
    AT_specification = 0x47,
    AT_type = 0x49,
    AT_data_bit_offset = 0x6b,
    AT_str_offsets_base = 0x72,
    AT_addr_base = 0x73,
    AT_GNU_addr_base = 0x2133,
};

enum Op : quint8 {
    OP_addr = 0x03,
    OP_plus_uconst = 0x23,
    OP_addrx = 0xa1,
    OP_GNU_addr_index = 0xfb,
};

// Name of a tag without the DW_TAG_ prefix ("structure_type"), for unusual types.
QString tagName(quint32 tag);

struct AttrSpec {
    quint32 name = 0;
    quint32 form = 0;
    qint64 implicitConst = 0;
};

struct Abbrev {
    quint32 tag = 0;
    bool hasChildren = false;
    std::vector<AttrSpec> attrs;
};

struct AbbrevTable {
    std::vector<Abbrev> dense; // index = code, for the usual 1..N numbering
    std::unordered_map<quint64, Abbrev> sparse;
    const Abbrev *find(quint64 code) const;
};

struct Die {
    quint64 offset = 0; // in .debug_info
    const Abbrev *abbrev = nullptr;
    qint32 parent = -1;
    qint32 firstChild = -1;
    qint32 nextSibling = -1;
};

struct Unit {
    quint64 offset = 0; // unit header start in .debug_info
    quint64 end = 0;
    quint16 version = 0;
    quint8 addrSize = 4;
    bool dwarf64 = false;
    const AbbrevTable *abbrevs = nullptr;
    quint64 strOffsetsBase = 8;
    quint64 addrBase = 8;
    std::vector<Die> dies; // in file order; dies[0] is the unit DIE
};

// A DIE inside a unit. Null when unit is null.
struct DieRef {
    const Unit *unit = nullptr;
    qint32 index = -1;

    bool isNull() const { return unit == nullptr || index < 0; }
    explicit operator bool() const { return !isNull(); }
    const Die &die() const { return unit->dies[size_t(index)]; }
    quint32 tag() const { return die().abbrev->tag; }
    quint64 offset() const { return die().offset; }
    bool operator==(const DieRef &o) const { return unit == o.unit && index == o.index; }
    bool operator!=(const DieRef &o) const { return !(*this == o); }
};

struct Attr {
    enum Class { None, Constant, SignedConstant, Address, Block, String, Reference, Flag, SecOffset, Other };
    Class cls = None;
    quint32 form = 0;
    quint64 u = 0; // Constant, Address, Reference (absolute .debug_info offset), Flag, SecOffset
    qint64 s = 0; // SignedConstant
    const quint8 *block = nullptr;
    quint64 blockLen = 0;
    const char *str = nullptr; // String (null when the string section is missing)
};

class Cursor;

// The .debug_info tree of an ELF file, every unit parsed up front.
// Attribute values are decoded on demand from the section data.
class DwarfInfo {
public:
    // Throws ElfError.
    void load(const ElfFile &elf);

    const std::vector<std::unique_ptr<Unit>> &units() const { return m_units; }
    DieRef unitDie(const Unit &unit) const { return unit.dies.empty() ? DieRef() : DieRef{&unit, 0}; }

    DieRef parent(DieRef d) const;
    DieRef firstChild(DieRef d) const;
    DieRef nextSibling(DieRef d) const;
    DieRef dieAt(quint64 offset) const;

    bool attr(DieRef d, quint32 at, Attr *out) const;
    bool has(DieRef d, quint32 at) const { return attr(d, at, nullptr); }
    // Constant-class attributes only (data1..8, sdata, udata, implicit_const).
    std::optional<qint64> intAttr(DieRef d, quint32 at) const;
    // Null QString when the attribute is missing or not a string.
    QString strAttr(DieRef d, quint32 at) const;
    // The DIE an attribute refers to; null if missing or unresolvable.
    DieRef refAttr(DieRef d, quint32 at) const;
    // Address from .debug_addr (DW_OP_addrx, DW_FORM_addrx). Returns false if unavailable.
    bool indexedAddress(const Unit &unit, quint64 index, quint64 *out) const;

private:
    void parseUnits();
    const AbbrevTable *abbrevTable(quint64 offset);
    void decodeForm(quint32 form, qint64 implicitConst, Cursor &c, const Unit &u, Attr *out) const;
    const char *stringAt(const QByteArray &section, quint64 offset) const;

    QByteArray m_info, m_abbrev, m_str, m_lineStr, m_strOffsets, m_addr;
    std::unordered_map<quint64, std::unique_ptr<AbbrevTable>> m_abbrevTables;
    std::vector<std::unique_ptr<Unit>> m_units;
};

} // namespace dw
} // namespace rtm
