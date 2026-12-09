// Prints every variable of an ELF file as text, one node per line (development tool).
//   elfdump firmware.elf [out.txt]
// Arrays show their first three and their last element.
#include "core/error.h"
#include "core/symbols.h"

#include <QCoreApplication>
#include <QFile>
#include <QStringList>
#include <QTextStream>

#include <cstdio>

using namespace rtm;

static QString leafText(const VarNode &node)
{
    const auto leaf = node.toLeaf();
    if (!leaf)
        return QStringLiteral("-");
    QString flags;
    if (leaf->isFloat) flags += QLatin1Char('F');
    if (leaf->isSigned) flags += QLatin1Char('S');
    if (leaf->isPointer) flags += QLatin1Char('P');
    QStringList enums;
    if (leaf->enumerators)
        for (const auto &[value, name] : *leaf->enumerators)
            enums << QStringLiteral("%1=%2").arg(value).arg(name);
    return QStringLiteral("%1,%2,%3,%4,%5")
        .arg(leaf->readSize)
        .arg(flags)
        .arg(leaf->bitShift)
        .arg(leaf->bitSize)
        .arg(enums.join(QLatin1Char(';')));
}

static void dump(QTextStream &out, const VarNode &node, int depth)
{
    out << QString(depth * 2, QLatin1Char(' ')) << node.name << '|' << node.path << '|' << node.typeLabel() << '|'
        << "0x" << QString::number(node.address, 16).toUpper().rightJustified(8, QLatin1Char('0')) << '|'
        << node.size() << '|' << node.file << '|' << leafText(node) << '\n';
    if (depth >= 12 || !node.hasChildren())
        return;
    const std::vector<VarNode> children = node.children();
    const bool array = node.type->kind == TypeKind::Array;
    for (size_t i = 0; i < children.size(); ++i) {
        if (array && i >= 3 && i + 1 != children.size())
            continue;
        dump(out, children[i], depth + 1);
    }
}

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    const QStringList args = app.arguments();
    if (args.size() < 2) {
        std::fprintf(stderr, "usage: elfdump firmware.elf [out.txt]\n");
        return 2;
    }
    try {
        const auto symbols = loadElf(args[1]);
        QFile file;
        if (args.size() > 2) {
            file.setFileName(args[2]);
            if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
                return 1;
        } else {
            file.open(stdout, QIODevice::WriteOnly);
        }
        QTextStream out(&file);
        out.setEncoding(QStringConverter::Utf8);
        for (const VarNode &node : symbols->variables)
            dump(out, node, 0);
    } catch (const std::exception &e) {
        std::fprintf(stderr, "%s\n", e.what());
        return 1;
    }
    return 0;
}
