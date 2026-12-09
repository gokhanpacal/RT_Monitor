#include "core/elf_file.h"

#include "core/error.h"

#include <QCoreApplication>
#include <QFile>
#include <QFileInfo>
#include <QtEndian>

namespace rtm {

namespace {

quint16 rd16(const QByteArray &d, quint64 off)
{
    return qFromLittleEndian<quint16>(d.constData() + off);
}
quint32 rd32(const QByteArray &d, quint64 off)
{
    return qFromLittleEndian<quint32>(d.constData() + off);
}
quint64 rd64(const QByteArray &d, quint64 off)
{
    return qFromLittleEndian<quint64>(d.constData() + off);
}

[[noreturn]] void corrupt()
{
    throw ElfError(QCoreApplication::translate("Elf", "The ELF file is corrupt or incomplete."));
}

} // namespace

void ElfFile::load(const QString &path)
{
    m_path = path;
    m_sections.clear();

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        throw ElfError(QCoreApplication::translate("Elf", "Could not open the file: %1\n%2").arg(path, file.errorString()));
    m_data = file.readAll();
    const QByteArray &d = m_data;

    if (d.size() < 16 || d[0] != 0x7F || d[1] != 'E' || d[2] != 'L' || d[3] != 'F')
        throw ElfError(QCoreApplication::translate("Elf", "This is not an ELF file: %1").arg(QFileInfo(path).fileName()));
    const int cls = d[4];
    if (cls != 1 && cls != 2)
        throw ElfError(QCoreApplication::translate("Elf", "Unknown ELF class."));
    if (d[5] != 1)
        throw ElfError(QCoreApplication::translate("Elf", "Big-endian ELF files are not supported."));
    m_is64 = cls == 2;

    const quint64 headerSize = m_is64 ? 64 : 52;
    if (quint64(d.size()) < headerSize)
        corrupt();
    const quint64 shoff = m_is64 ? rd64(d, 0x28) : rd32(d, 0x20);
    const quint16 shentsize = rd16(d, m_is64 ? 0x3A : 0x2E);
    quint64 shnum = rd16(d, m_is64 ? 0x3C : 0x30);
    quint32 shstrndx = rd16(d, m_is64 ? 0x3E : 0x32);
    if (shoff == 0)
        return; // no sections
    const quint64 minEntry = m_is64 ? 64 : 40;
    if (shentsize < minEntry || shoff >= quint64(d.size()))
        corrupt();

    // Fills a section header; returns the offset of its name in the section name table.
    auto readHeader = [&](quint64 index, ElfSection &s) -> quint32 {
        const quint64 off = shoff + index * shentsize;
        if (off + minEntry > quint64(d.size()))
            corrupt();
        s.type = rd32(d, off + 4);
        if (m_is64) {
            s.flags = rd64(d, off + 8);
            s.addr = rd64(d, off + 16);
            s.offset = rd64(d, off + 24);
            s.size = rd64(d, off + 32);
        } else {
            s.flags = rd32(d, off + 8);
            s.addr = rd32(d, off + 12);
            s.offset = rd32(d, off + 16);
            s.size = rd32(d, off + 20);
        }
        return rd32(d, off);
    };
    auto linkOf = [&](quint64 index) {
        return rd32(d, shoff + index * shentsize + (m_is64 ? 40 : 24));
    };

    // Extended numbering: the real counts live in section 0.
    if (shnum == 0) {
        ElfSection first;
        readHeader(0, first);
        shnum = first.size;
    }
    if (shstrndx == 0xFFFF)
        shstrndx = linkOf(0);
    if (shnum > 65536 * 16)
        corrupt();

    std::vector<quint32> nameOffsets;
    for (quint64 i = 0; i < shnum; ++i) {
        ElfSection s;
        nameOffsets.push_back(readHeader(i, s));
        m_sections.push_back(s);
    }

    QByteArray names;
    if (shstrndx < m_sections.size()) {
        const ElfSection &strtab = m_sections[shstrndx];
        if (strtab.offset + strtab.size <= quint64(d.size()))
            names = d.mid(int(strtab.offset), int(strtab.size));
    }
    for (size_t i = 0; i < m_sections.size(); ++i) {
        const quint32 off = nameOffsets[i];
        m_sections[i].name = off < quint32(names.size()) ? QString::fromUtf8(names.constData() + off)
                                                         : QString();
    }
}

const ElfSection *ElfFile::section(const QString &name) const
{
    for (const ElfSection &s : m_sections)
        if (s.name == name)
            return &s;
    return nullptr;
}

QByteArray ElfFile::sectionData(const QString &name) const
{
    const ElfSection *s = section(name);
    return s ? sectionData(*s) : QByteArray();
}

QByteArray ElfFile::sectionData(const ElfSection &s) const
{
    if (s.isNoBits() || s.size == 0)
        return QByteArray();
    if (s.offset + s.size > quint64(m_data.size()) || s.size > quint64(INT_MAX))
        corrupt();
    QByteArray raw = m_data.mid(int(s.offset), int(s.size));
    if (!(s.flags & ElfSection::SHF_COMPRESSED))
        return raw;

    // Elf32_Chdr / Elf64_Chdr, then a zlib stream.
    const int chdrSize = m_is64 ? 24 : 12;
    if (raw.size() < chdrSize)
        corrupt();
    const quint32 type = rd32(raw, 0);
    const quint64 size = m_is64 ? rd64(raw, 8) : rd32(raw, 4);
    if (type != 1 /* ELFCOMPRESS_ZLIB */ || size > 0x7FFFFFFF)
        throw ElfError(QCoreApplication::translate("Elf", "Unsupported compressed section: %1").arg(s.name));
    QByteArray stream(4, Qt::Uninitialized);
    qToBigEndian<quint32>(quint32(size), stream.data()); // qUncompress wants the size first
    stream.append(raw.constData() + chdrSize, raw.size() - chdrSize);
    QByteArray out = qUncompress(stream);
    if (quint64(out.size()) != size)
        throw ElfError(QCoreApplication::translate("Elf", "Could not decompress the section: %1").arg(s.name));
    return out;
}

} // namespace rtm
