#pragma once

#include <QByteArray>
#include <QString>

#include <vector>

namespace rtm {

struct ElfSection {
    QString name;
    quint32 type = 0;
    quint64 flags = 0;
    quint64 addr = 0;
    quint64 offset = 0;
    quint64 size = 0;

    static constexpr quint32 SHT_NOBITS = 8;
    static constexpr quint64 SHF_ALLOC = 0x2;
    static constexpr quint64 SHF_COMPRESSED = 0x800;

    bool isAlloc() const { return (flags & SHF_ALLOC) != 0; }
    bool isNoBits() const { return type == SHT_NOBITS; }
};

// Minimal little-endian ELF32/ELF64 reader: section headers and section contents.
class ElfFile {
public:
    // Reads the whole file. Throws ElfError.
    void load(const QString &path);

    const QString &path() const { return m_path; }
    bool is64() const { return m_is64; }
    const std::vector<ElfSection> &sections() const { return m_sections; }
    const ElfSection *section(const QString &name) const;

    // Contents of a section, decompressed if needed. Empty for SHT_NOBITS. Throws ElfError.
    QByteArray sectionData(const ElfSection &section) const;
    QByteArray sectionData(const QString &name) const;

private:
    QString m_path;
    QByteArray m_data;
    bool m_is64 = false;
    std::vector<ElfSection> m_sections;
};

} // namespace rtm
