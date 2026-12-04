"""Reads global and static variables (and their types) from an ELF file's DWARF info.

The result is a tree: top-level variables are VarNode objects, and struct/union/array
nodes create their children on demand (node.children()). Scalar nodes (base types,
enums, pointers, bitfields) turn into a Leaf, which knows how to decode raw memory.
"""
from __future__ import annotations

import dataclasses
import os
import struct
from dataclasses import dataclass, field
from typing import Callable, Optional

from elftools.elf.constants import SH_FLAGS
from elftools.elf.elffile import ELFFile

# DW_ATE_* base type encodings
_ATE_BOOLEAN = 0x02
_ATE_FLOAT = 0x04
_ATE_SIGNED = 0x05
_ATE_SIGNED_CHAR = 0x06
_ATE_UNSIGNED = 0x07
_ATE_UNSIGNED_CHAR = 0x08
_ATE_UTF = 0x10
_SIGNED_ENCODINGS = (_ATE_SIGNED, _ATE_SIGNED_CHAR)

_DW_OP_ADDR = 0x03
_DW_OP_PLUS_UCONST = 0x23

# Arrays bigger than this only show their first elements in the tree.
MAX_ARRAY_CHILDREN = 1024

_QUALIFIER_TAGS = {
    "DW_TAG_const_type": "const ",
    "DW_TAG_volatile_type": "volatile ",
    "DW_TAG_restrict_type": "",
    "DW_TAG_atomic_type": "_Atomic ",
    "DW_TAG_immutable_type": "",
    "DW_TAG_packed_type": "",
}
_AGGREGATE_TAGS = {
    "DW_TAG_structure_type": "struct",
    "DW_TAG_class_type": "class",
    "DW_TAG_union_type": "union",
}


class ElfError(Exception):
    pass


@dataclass(eq=False)
class TypeInfo:
    kind: str  # base, enum, pointer, struct, union, array, void, func, unknown
    name: str
    size: int
    encoding: int = 0  # base types: DW_ATE_*
    signed: bool = False  # enums
    enumerators: dict = field(default_factory=dict)  # enums: value -> name
    members: list = field(default_factory=list)  # struct/union: list[Member]
    element: Optional["TypeInfo"] = None  # arrays
    dims: list = field(default_factory=list)  # arrays: element count per dimension


@dataclass(eq=False)
class Member:
    name: Optional[str]  # None for anonymous struct/union members
    offset: int  # byte offset inside the parent
    type: TypeInfo
    bit_shift: int = 0  # bitfields: bit position inside the bytes at `offset`
    bit_size: int = 0  # bitfields: width, 0 for normal members


@dataclass(eq=False)
class Leaf:
    """A scalar value that can be sampled: where to read it and how to decode it."""

    path: str
    address: int
    read_size: int
    type_name: str
    is_float: bool = False
    signed: bool = False
    bit_shift: int = 0
    bit_size: int = 0
    enumerators: dict = field(default_factory=dict)
    is_pointer: bool = False

    def decode(self, data: bytes):
        if self.is_float:
            return struct.unpack("<f" if self.read_size == 4 else "<d", data)[0]
        raw = int.from_bytes(data, "little")
        width = self.read_size * 8
        if self.bit_size:
            raw = (raw >> self.bit_shift) & ((1 << self.bit_size) - 1)
            width = self.bit_size
        if self.signed and raw >> (width - 1):
            raw -= 1 << width
        return raw

    def format(self, value) -> str:
        if value is None:
            return ""
        if self.is_float:
            return f"{value:.7g}"
        if self.is_pointer:
            return f"0x{value:0{self.read_size * 2}X}"
        if self.enumerators and value in self.enumerators:
            return f"{self.enumerators[value]} ({value})"
        return str(value)


@dataclass(eq=False)
class VarNode:
    name: str  # text shown in the tree
    path: str  # full C-like expression, unique, used as the log column name
    address: int
    type: TypeInfo
    file: str = ""
    bit_shift: int = 0
    bit_size: int = 0
    anonymous: bool = False

    @property
    def size(self) -> int:
        if self.bit_size:
            return (self.bit_shift + self.bit_size + 7) // 8
        return self.type.size

    @property
    def type_label(self) -> str:
        if self.bit_size:
            return f"{self.type.name} : {self.bit_size}"
        return self.type.name

    def has_children(self) -> bool:
        t = self.type
        if t.kind in ("struct", "union"):
            return bool(t.members)
        if t.kind == "array":
            return bool(t.dims) and t.dims[0] > 0 and t.element is not None and t.element.size > 0
        return False

    def array_length(self) -> int:
        return self.type.dims[0] if self.type.kind == "array" and self.type.dims else 0

    def children(self) -> list["VarNode"]:
        t = self.type
        if t.kind in ("struct", "union"):
            out = []
            for m in t.members:
                anon = m.name is None
                out.append(
                    VarNode(
                        name="<anonim>" if anon else m.name,
                        path=self.path if anon else f"{self.path}.{m.name}",
                        address=self.address + m.offset,
                        type=m.type,
                        file=self.file,
                        bit_shift=m.bit_shift,
                        bit_size=m.bit_size,
                        anonymous=anon,
                    )
                )
            return out
        if t.kind == "array" and self.has_children():
            if len(t.dims) > 1:
                rest = t.dims[1:]
                count = 1
                for d in rest:
                    count *= d
                sub = TypeInfo(
                    kind="array",
                    name=t.element.name + "".join(f"[{d}]" for d in rest),
                    size=t.element.size * count,
                    element=t.element,
                    dims=rest,
                )
            else:
                sub = t.element
            n = min(t.dims[0], MAX_ARRAY_CHILDREN)
            return [
                VarNode(
                    name=f"[{i}]",
                    path=f"{self.path}[{i}]",
                    address=self.address + i * sub.size,
                    type=sub,
                    file=self.file,
                )
                for i in range(n)
            ]
        return []

    def to_leaf(self) -> Optional[Leaf]:
        """A Leaf for scalar nodes whose size can be decoded, otherwise None."""
        t = self.type
        common = dict(path=self.path, address=self.address, type_name=self.type_label)
        if self.bit_size:
            if t.kind not in ("base", "enum") or t.encoding == _ATE_FLOAT:
                return None
            signed = t.signed if t.kind == "enum" else t.encoding in _SIGNED_ENCODINGS
            return Leaf(
                read_size=self.size,
                signed=signed,
                bit_shift=self.bit_shift,
                bit_size=self.bit_size,
                enumerators=t.enumerators,
                **common,
            )
        if t.kind == "base":
            if t.encoding == _ATE_FLOAT:
                return Leaf(read_size=t.size, is_float=True, **common) if t.size in (4, 8) else None
            if t.size not in (1, 2, 4, 8):
                return None
            return Leaf(read_size=t.size, signed=t.encoding in _SIGNED_ENCODINGS, **common)
        if t.kind == "enum" and t.size in (1, 2, 4, 8):
            return Leaf(read_size=t.size, signed=t.signed, enumerators=t.enumerators, **common)
        if t.kind == "pointer" and t.size in (2, 4, 8):
            return Leaf(read_size=t.size, is_pointer=True, **common)
        return None


@dataclass
class ElfSymbols:
    path: str
    variables: list  # list[VarNode], sorted by name

    def find(self, path: str) -> Optional[VarNode]:
        """Finds the node for a path such as 'g_motor.pid.kp' or 'g_matrix[1][2]'."""
        for top in self.variables:
            if path == top.path:
                return top
            if path.startswith(top.path) and path[len(top.path)] in ".[":
                found = _find_below(top, path)
                if found is not None:
                    return found
        return None


def _find_below(node: VarNode, path: str) -> Optional[VarNode]:
    for child in node.children():
        if child.path == path and not child.anonymous:
            return child
        if path.startswith(child.path) and (child.anonymous or path[len(child.path)] in ".["):
            found = _find_below(child, path)
            if found is not None:
                return found
    return None


def _uleb128(data: list, pos: int) -> int:
    result = shift = 0
    while pos < len(data):
        b = data[pos]
        result |= (b & 0x7F) << shift
        pos += 1
        if not b & 0x80:
            break
        shift += 7
    return result


def _int_attr(die, name: str, default=None):
    attr = die.attributes.get(name)
    if attr is None or not isinstance(attr.value, int):
        return default
    return attr.value


def _str_attr(die, name: str) -> Optional[str]:
    attr = die.attributes.get(name)
    if attr is None:
        return None
    value = attr.value
    return value.decode("utf-8", "replace") if isinstance(value, bytes) else str(value)


class _TypeParser:
    def __init__(self):
        self._cache: dict[int, TypeInfo] = {}

    @staticmethod
    def _target(die):
        if "DW_AT_type" not in die.attributes:
            return None
        return die.get_DIE_from_attribute("DW_AT_type")

    def type_of(self, die) -> TypeInfo:
        target = self._target(die)
        if target is None:
            return TypeInfo(kind="void", name="void", size=0)
        return self.parse(target)

    def name_of(self, die, depth: int = 0) -> str:
        if die is None:
            return "void"
        if depth > 10:
            return "..."
        tag = die.tag
        name = _str_attr(die, "DW_AT_name")
        if tag in ("DW_TAG_base_type", "DW_TAG_typedef", "DW_TAG_unspecified_type"):
            return name or "?"
        if tag in _AGGREGATE_TAGS or tag == "DW_TAG_enumeration_type":
            kw = _AGGREGATE_TAGS.get(tag, "enum")
            return f"{kw} {name}" if name else f"{kw} {{...}}"
        if tag in ("DW_TAG_pointer_type", "DW_TAG_reference_type", "DW_TAG_rvalue_reference_type"):
            mark = "*" if tag == "DW_TAG_pointer_type" else "&"
            return self.name_of(self._target(die), depth + 1) + mark
        if tag in _QUALIFIER_TAGS:
            prefix = _QUALIFIER_TAGS[tag]
            inner = self.name_of(self._target(die), depth + 1)
            # const arrays carry the qualifier on both the array and its elements
            if prefix and inner.endswith("]") and prefix in inner.split("[")[0]:
                return inner
            return prefix + inner
        if tag == "DW_TAG_array_type":
            dims = "".join(f"[{d}]" if d else "[]" for d in self._dims(die))
            return self.name_of(self._target(die), depth + 1) + dims
        if tag == "DW_TAG_subroutine_type":
            return "function"
        return name or tag.replace("DW_TAG_", "")

    @staticmethod
    def _dims(die) -> list:
        dims = []
        for sub in die.iter_children():
            if sub.tag not in ("DW_TAG_subrange_type", "DW_TAG_enumeration_type"):
                continue
            count = _int_attr(sub, "DW_AT_count")
            if count is None:
                upper = _int_attr(sub, "DW_AT_upper_bound")
                lower = _int_attr(sub, "DW_AT_lower_bound", 0)
                # Flexible arrays have no upper bound; some compilers write -1 / 0xFFFFFFFF.
                count = upper - lower + 1 if upper is not None and upper < 0x7FFFFFFF else 0
            dims.append(max(count, 0))
        return dims

    def parse(self, die) -> TypeInfo:
        cached = self._cache.get(die.offset)
        if cached is not None:
            return cached
        tag = die.tag
        name = self.name_of(die)
        size = _int_attr(die, "DW_AT_byte_size", 0)

        if tag == "DW_TAG_typedef" or tag in _QUALIFIER_TAGS:
            inner = self.type_of(die)
            info = dataclasses.replace(inner, name=name)
        elif tag == "DW_TAG_base_type":
            info = TypeInfo(kind="base", name=name, size=size, encoding=_int_attr(die, "DW_AT_encoding", 0))
        elif tag == "DW_TAG_enumeration_type":
            info = self._parse_enum(die, name, size)
        elif tag in ("DW_TAG_pointer_type", "DW_TAG_reference_type", "DW_TAG_rvalue_reference_type"):
            info = TypeInfo(kind="pointer", name=name, size=size or die.cu["address_size"])
        elif tag in _AGGREGATE_TAGS:
            kind = "union" if tag == "DW_TAG_union_type" else "struct"
            info = TypeInfo(kind=kind, name=name, size=size)
            self._cache[die.offset] = info  # before members, in case of self references
            self._parse_members(die, info)
        elif tag == "DW_TAG_array_type":
            element = self.type_of(die)
            dims = self._dims(die)
            count = 1
            for d in dims:
                count *= d
            info = TypeInfo(kind="array", name=name, size=size or element.size * count, element=element, dims=dims)
        elif tag == "DW_TAG_subroutine_type":
            info = TypeInfo(kind="func", name=name, size=0)
        else:
            info = TypeInfo(kind="unknown", name=name, size=size)
        self._cache[die.offset] = info
        return info

    def _parse_enum(self, die, name: str, size: int) -> TypeInfo:
        values = {}
        for child in die.iter_children():
            if child.tag == "DW_TAG_enumerator":
                value = _int_attr(child, "DW_AT_const_value")
                if value is not None:
                    values[value] = _str_attr(child, "DW_AT_name") or "?"
        underlying = self._target(die)
        if underlying is not None:
            base = self.parse(underlying)
            signed = base.kind == "base" and base.encoding in _SIGNED_ENCODINGS
            size = size or base.size
        else:
            signed = any(v < 0 for v in values)
        # DWARF stores the raw value; turn e.g. 0xFF into -1 for signed enums of size 1.
        if signed and size:
            bits = size * 8
            values = {(v - (1 << bits) if v >> (bits - 1) & 1 and v > 0 else v): n for v, n in values.items()}
        return TypeInfo(kind="enum", name=name, size=size, signed=signed, enumerators=values)

    def _parse_members(self, die, info: TypeInfo) -> None:
        for child in die.iter_children():
            if child.tag != "DW_TAG_member":
                continue
            if "DW_AT_external" in child.attributes or "DW_AT_declaration" in child.attributes:
                continue  # C++ static data member: lives elsewhere
            mtype = self.type_of(child)
            name = _str_attr(child, "DW_AT_name")
            offset = self._member_offset(child)
            bit_size = _int_attr(child, "DW_AT_bit_size", 0)
            shift = 0
            if bit_size:
                data_bit_offset = _int_attr(child, "DW_AT_data_bit_offset")
                if data_bit_offset is None:
                    # DWARF 2/3 style: bit_offset counts from the MSB of the storage unit.
                    storage = _int_attr(child, "DW_AT_byte_size", mtype.size)
                    bit_offset = _int_attr(child, "DW_AT_bit_offset", 0)
                    data_bit_offset = offset * 8 + storage * 8 - bit_offset - bit_size
                offset, shift = divmod(data_bit_offset, 8)
            info.members.append(Member(name=name, offset=offset, type=mtype, bit_shift=shift, bit_size=bit_size))

    @staticmethod
    def _member_offset(die) -> int:
        attr = die.attributes.get("DW_AT_data_member_location")
        if attr is None:
            return 0
        if isinstance(attr.value, int):
            return attr.value
        expr = list(attr.value)
        if expr and expr[0] == _DW_OP_PLUS_UCONST:
            return _uleb128(expr, 1)
        return 0


def _follow(die, attr_name: str):
    if attr_name in die.attributes:
        try:
            return die.get_DIE_from_attribute(attr_name)
        except Exception:
            return None
    return None


def _origin(die):
    """The DIE that holds name/type: DW_AT_specification or DW_AT_abstract_origin, if any."""
    for attr_name in ("DW_AT_specification", "DW_AT_abstract_origin"):
        target = _follow(die, attr_name)
        if target is not None:
            return _origin(target) if target is not die else target
    return die


def load_elf(path: str, progress: Optional[Callable[[int, int], None]] = None) -> ElfSymbols:
    """Parses the ELF file. `progress(done, total)` is called once per compile unit."""
    with open(path, "rb") as stream:
        elf = ELFFile(stream)
        if not elf.little_endian:
            raise ElfError("Big-endian ELF dosyalarÄ± desteklenmiyor.")
        if not elf.has_dwarf_info():
            raise ElfError("ELF dosyasÄ±nda debug (DWARF) bilgisi yok. Projeyi -g ile derleyin.")

        ranges = [
            (s["sh_addr"], s["sh_addr"] + s["sh_size"])
            for s in elf.iter_sections()
            if s["sh_flags"] & SH_FLAGS.SHF_ALLOC and s["sh_size"] > 0
        ]

        def mapped(addr: int, size: int) -> bool:
            return any(lo <= addr and addr + max(size, 1) <= hi for lo, hi in ranges)

        dwarf = elf.get_dwarf_info()
        cus = list(dwarf.iter_CUs())
        types = _TypeParser()
        found: dict[tuple, VarNode] = {}

        for index, cu in enumerate(cus):
            top = cu.get_top_DIE()
            cu_file = os.path.basename(_str_attr(top, "DW_AT_name") or "")
            addr_size = cu["address_size"]
            _collect(top, "", cu_file, addr_size, types, mapped, found)
            if progress:
                progress(index + 1, len(cus))

    variables = sorted(found.values(), key=lambda v: (v.path.lower(), v.address))
    _make_paths_unique(variables)
    return ElfSymbols(path=path, variables=variables)


_SCOPE_TAGS = ("DW_TAG_subprogram", "DW_TAG_lexical_block", "DW_TAG_namespace")


def _collect(parent, scope: str, cu_file: str, addr_size: int, types, mapped, found) -> None:
    for die in parent.iter_children():
        tag = die.tag
        if tag == "DW_TAG_variable":
            node = _variable(die, scope, cu_file, addr_size, types, mapped)
            if node is not None:
                found.setdefault((node.path, node.address), node)
        elif tag in _SCOPE_TAGS:
            if tag == "DW_TAG_lexical_block":
                inner = scope
            else:
                name = _str_attr(_origin(die), "DW_AT_name")
                inner = f"{scope}{name}::" if name else scope
            _collect(die, inner, cu_file, addr_size, types, mapped, found)


def _variable(die, scope: str, cu_file: str, addr_size: int, types, mapped) -> Optional[VarNode]:
    loc = die.attributes.get("DW_AT_location")
    if loc is None or not isinstance(loc.value, list):
        return None  # extern declaration, register/stack variable or location list
    expr = loc.value
    if len(expr) != 1 + addr_size or expr[0] != _DW_OP_ADDR:
        return None  # not a plain static address (e.g. thread local)
    address = int.from_bytes(bytes(expr[1:]), "little")

    origin = _origin(die)
    name = _str_attr(die, "DW_AT_name") or _str_attr(origin, "DW_AT_name")
    if not name:
        return None
    type_die = die if "DW_AT_type" in die.attributes else origin
    vtype = types.type_of(type_die)
    if vtype.kind in ("void", "func"):
        return None
    if not mapped(address, vtype.size):
        return None  # removed by the linker (--gc-sections) or not in any loaded section

    if origin is not die and not scope:
        owner = origin.get_parent()
        if owner is not None and owner.tag in ("DW_TAG_structure_type", "DW_TAG_class_type", "DW_TAG_namespace"):
            owner_name = _str_attr(owner, "DW_AT_name")
            if owner_name:
                name = f"{owner_name}::{name}"
    path = scope + name
    return VarNode(name=path, path=path, address=address, type=vtype, file=cu_file)


def _make_paths_unique(variables: list) -> None:
    by_path: dict[str, list] = {}
    for v in variables:
        by_path.setdefault(v.path, []).append(v)
    for group in by_path.values():
        if len(group) < 2:
            continue
        for v in group:
            v.path = f"{v.file}::{v.path}"
    seen: dict[str, int] = {}
    for v in variables:
        seen[v.path] = seen.get(v.path, 0) + 1
    for v in variables:
        if seen[v.path] > 1:
            v.path = f"{v.path}@0x{v.address:08X}"
    for v in variables:
        v.name = v.path

