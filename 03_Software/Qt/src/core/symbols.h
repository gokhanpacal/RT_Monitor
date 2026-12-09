#pragma once

// Global and static variables (and their types) read from an ELF file's DWARF info.
//
// The result is a tree: top-level variables are VarNode objects, and struct/union/array
// nodes create their children on demand (VarNode::children()). Scalar nodes (base types,
// enums, pointers, bitfields) turn into a Leaf, which knows how to decode raw memory.

#include "core/value.h"

#include <QString>

#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <vector>

namespace rtm {

// Arrays bigger than this only show their first elements in the tree.
constexpr int MAX_ARRAY_CHILDREN = 1024;

// DW_ATE_* base type encodings
namespace ate {
constexpr int Boolean = 0x02;
constexpr int Float = 0x04;
constexpr int Signed = 0x05;
constexpr int SignedChar = 0x06;
constexpr int Unsigned = 0x07;
constexpr int UnsignedChar = 0x08;
inline bool isSigned(int encoding) { return encoding == Signed || encoding == SignedChar; }
} // namespace ate

enum class TypeKind { Base, Enum, Pointer, Struct, Union, Array, Void, Func, Unknown };

struct TypeInfo;
using TypePtr = std::shared_ptr<TypeInfo>;
using EnumMap = std::map<qint64, QString>; // value -> name
using EnumPtr = std::shared_ptr<const EnumMap>;

struct Member {
    QString name;
    bool anonymous = false; // unnamed struct/union member
    qint64 offset = 0; // byte offset inside the parent
    TypePtr type;
    int bitShift = 0; // bitfields: bit position inside the bytes at `offset`
    int bitSize = 0; // bitfields: width, 0 for normal members
};

struct TypeInfo {
    TypeKind kind = TypeKind::Unknown;
    QString name;
    qint64 size = 0;
    int encoding = 0; // base types: DW_ATE_*
    bool isSigned = false; // enums
    EnumPtr enumerators; // enums
    std::vector<Member> members; // struct/union
    TypePtr element; // arrays
    std::vector<qint64> dims; // arrays: element count per dimension
};

// A scalar value that can be sampled: where to read it and how to decode it.
struct Leaf {
    QString path;
    quint64 address = 0;
    int readSize = 0;
    QString typeName;
    bool isFloat = false;
    bool isSigned = false;
    int bitShift = 0;
    int bitSize = 0;
    EnumPtr enumerators;
    bool isPointer = false;

    // `data` holds readSize bytes, little-endian.
    Value decode(const char *data) const;
    // Text for the watch table ("" for an empty value).
    QString format(const Value &value) const;
};

struct VarNode {
    QString name; // text shown in the tree
    QString path; // full C-like expression, unique, used as the log column name
    quint64 address = 0;
    TypePtr type;
    QString file;
    int bitShift = 0;
    int bitSize = 0;
    bool anonymous = false;

    qint64 size() const;
    QString typeLabel() const;
    bool hasChildren() const;
    qint64 arrayLength() const;
    std::vector<VarNode> children() const;
    // A Leaf for scalar nodes whose size can be decoded.
    std::optional<Leaf> toLeaf() const;
};

struct ElfSymbols {
    QString path;
    std::vector<VarNode> variables; // sorted by path

    // The node for a path such as "g_motor.pid.kp" or "g_matrix[1][2]".
    std::optional<VarNode> find(const QString &path) const;
};

using LoadProgress = std::function<void(int done, int total)>;

// Parses the ELF file. `progress(done, total)` is called once per compile unit.
// Throws ElfError.
std::shared_ptr<ElfSymbols> loadElf(const QString &path, const LoadProgress &progress = {});

} // namespace rtm
