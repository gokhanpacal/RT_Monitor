// Core tests: ELF/DWARF parsing, decoding, read planning, sampling and CSV output.
// Run: ctest --test-dir build   (or build\test_core.exe)

#include "core/error.h"
#include "core/history.h"
#include "core/probe.h"
#include "core/sampler.h"
#include "core/symbols.h"

#include <QFile>
#include <QTemporaryDir>
#include <QTextStream>
#include <QThread>
#include <QtTest>

#include <algorithm>
#include <cmath>

using namespace rtm;

namespace {

const QString FIXTURES = QStringLiteral(FIXTURES_DIR);
const QStringList ELF_FILES = {QStringLiteral("sample_gcc7.elf"), QStringLiteral("sample_gcc14.elf")};

QString fixture(const QString &name)
{
    return FIXTURES + QLatin1Char('/') + name;
}

// Initial values from tests/fixtures/sample.c
struct Expected {
    const char *path;
    double value;
    bool isFloat;
};
const Expected EXPECTED[] = {
    {"g_u8", 200, false},
    {"g_i8", -100, false},
    {"g_u16", 60000, false},
    {"g_i16", -30000, false},
    {"g_u32", 4000000000.0, false},
    {"g_i32", -2000000000, false},
    {"g_i64", -1234567890123.0, false},
    {"g_f32", 3.14159, true},
    {"g_f64", -2.718281828459045, true},
    {"g_bool", 1, false},
    {"g_mode", 2, false},
    {"g_matrix[0][0]", 1, false},
    {"g_matrix[0][1]", -2, false},
    {"g_matrix[1][2]", -6, false},
    {"g_motor.pid.kp", 1.5, true},
    {"g_motor.pid.ki", 0.25, true},
    {"g_motor.pid.kd", -0.125, true},
    {"g_motor.pid.integral", -42, false},
    {"g_motor.mode", 1, false},
    {"g_motor.samples[3]", 40, false},
    {"g_motor.flags.a", 5, false},
    {"g_motor.flags.b", 17, false},
    {"g_motor.flags.c", 1000, false},
    {"g_motor.flags.d", -20, false},
    {"g_motor.flags.e", 1, false},
    {"g_motor.word", double(0xA1B2C3D4u), false},
    {"g_motor.bytes[0]", 0xD4, false},
    {"g_motor.bytes[3]", 0xA1, false},
    {"g_motor.pos.x", -7, false},
    {"g_motor.pos.y", 8, false},
    {"g_bss_counter", 0, false},
    {"s_file_static", 77, false},
    {"tick::s_calls", 5, false},
};

Value readLeaf(SimProbe &probe, const Leaf &leaf)
{
    const QByteArray data = probe.read(leaf.address, quint32(leaf.readSize));
    return leaf.decode(data.constData());
}

double asDouble(const Value &v)
{
    switch (v.kind) {
    case Value::Signed: return double(v.i);
    case Value::Unsigned: return double(v.u);
    case Value::Float: return v.f;
    default: return std::nan("");
    }
}

// Prints every node like tests/elfdump.cpp (arrays: first three and last element).
void dumpNode(QStringList &out, const VarNode &node, int depth)
{
    QString leafText = QStringLiteral("-");
    if (const auto leaf = node.toLeaf()) {
        QString flags;
        if (leaf->isFloat) flags += QLatin1Char('F');
        if (leaf->isSigned) flags += QLatin1Char('S');
        if (leaf->isPointer) flags += QLatin1Char('P');
        QStringList enums;
        if (leaf->enumerators)
            for (const auto &[value, name] : *leaf->enumerators)
                enums << QStringLiteral("%1=%2").arg(value).arg(name);
        leafText = QStringLiteral("%1,%2,%3,%4,%5").arg(leaf->readSize).arg(flags).arg(leaf->bitShift)
                       .arg(leaf->bitSize).arg(enums.join(QLatin1Char(';')));
    }
    out << QString(depth * 2, QLatin1Char(' ')) + QStringLiteral("%1|%2|%3|0x%4|%5|%6|%7")
               .arg(node.name, node.path, node.typeLabel(),
                    QString::number(node.address, 16).toUpper().rightJustified(8, QLatin1Char('0')))
               .arg(node.size())
               .arg(node.file, leafText);
    if (depth >= 12 || !node.hasChildren())
        return;
    const std::vector<VarNode> children = node.children();
    const bool array = node.type->kind == TypeKind::Array;
    for (size_t i = 0; i < children.size(); ++i)
        if (!array || i < 3 || i + 1 == children.size())
            dumpNode(out, children[i], depth + 1);
}

class BrokenProbe : public Probe {
public:
    void open() override {}
    QByteArray read(quint64, quint32) override { throw ProbeError(QStringLiteral("USB kesildi")); }
    void close() override {}
};

QStringList readLines(const QString &path, bool *hadBom = nullptr)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return {};
    QByteArray data = f.readAll();
    if (hadBom)
        *hadBom = data.startsWith("\xEF\xBB\xBF");
    if (data.startsWith("\xEF\xBB\xBF"))
        data = data.mid(3);
    QStringList lines = QString::fromUtf8(data).split(QStringLiteral("\r\n"));
    if (!lines.isEmpty() && lines.last().isEmpty())
        lines.removeLast();
    return lines;
}

} // namespace

class CoreTest : public QObject {
    Q_OBJECT

private slots:
    void valuesDecodeFromElfImage()
    {
        for (const QString &name : ELF_FILES) {
            const auto symbols = loadElf(fixture(name));
            SimProbe probe(fixture(name));
            probe.open();
            for (const Expected &e : EXPECTED) {
                const auto node = symbols->find(QLatin1String(e.path));
                QVERIFY2(node.has_value(), qPrintable(name + QLatin1Char(' ') + QLatin1String(e.path)));
                const auto leaf = node->toLeaf();
                QVERIFY2(leaf.has_value(), e.path);
                const Value v = readLeaf(probe, *leaf);
                if (e.isFloat)
                    QVERIFY2(std::fabs(asDouble(v) - e.value) <= 1e-6 * std::fabs(e.value),
                             qPrintable(QStringLiteral("%1 %2: %3").arg(name, QLatin1String(e.path)).arg(asDouble(v))));
                else
                    QVERIFY2(asDouble(v) == e.value,
                             qPrintable(QStringLiteral("%1 %2: %3").arg(name, QLatin1String(e.path)).arg(asDouble(v))));
            }
            // 64-bit unsigned value, exact
            const auto u64 = symbols->find(QStringLiteral("g_u64"))->toLeaf();
            const Value v = readLeaf(probe, *u64);
            QCOMPARE(int(v.kind), int(Value::Unsigned));
            QCOMPARE(v.u, quint64(0x123456789ABCDEF0ull));
        }
    }

    void pointerAndEnumNames()
    {
        const QString path = fixture(QStringLiteral("sample_gcc14.elf"));
        const auto symbols = loadElf(path);
        SimProbe probe(path);
        probe.open();
        const auto ptr = symbols->find(QStringLiteral("g_ptr"))->toLeaf();
        const Value p = readLeaf(probe, *ptr);
        QCOMPARE(p.u, symbols->find(QStringLiteral("g_bss_counter"))->address);
        QCOMPARE(ptr->format(p), QStringLiteral("0x20000078"));
        const auto mode = symbols->find(QStringLiteral("g_mode"))->toLeaf();
        QCOMPARE(mode->format(Value::fromUnsigned(2)), QStringLiteral("MODE_FAULT (2)"));
        const auto f32 = symbols->find(QStringLiteral("g_f32"))->toLeaf();
        QCOMPARE(f32->format(readLeaf(probe, *f32)), QStringLiteral("3.14159"));
    }

    void structNodesAreNotLeaves()
    {
        const auto symbols = loadElf(fixture(QStringLiteral("sample_gcc14.elf")));
        QVERIFY(!symbols->find(QStringLiteral("g_motor"))->toLeaf());
        QVERIFY(!symbols->find(QStringLiteral("g_motor.pid"))->toLeaf());
        QVERIFY(!symbols->find(QStringLiteral("g_nope")));
    }

    // The whole variable tree must match what the Python (PyQt) version produced.
    void treeMatchesPythonVersion()
    {
        for (const QString &name : ELF_FILES) {
            const auto symbols = loadElf(fixture(name));
            QStringList actual;
            for (const VarNode &v : symbols->variables)
                dumpNode(actual, v, 0);
            QFile f(fixture(QString(name).replace(QStringLiteral(".elf"), QStringLiteral(".expected.txt"))));
            QVERIFY(f.open(QIODevice::ReadOnly | QIODevice::Text));
            QStringList expected = QString::fromUtf8(f.readAll()).split(QLatin1Char('\n'));
            if (!expected.isEmpty() && expected.last().isEmpty())
                expected.removeLast();
            QCOMPARE(actual.size(), expected.size());
            for (int i = 0; i < actual.size(); ++i)
                QCOMPARE(actual[i], expected[i]);
        }
    }

    void loadErrors()
    {
        QVERIFY_EXCEPTION_THROWN(loadElf(fixture(QStringLiteral("sample.c"))), ElfError);
        QVERIFY_EXCEPTION_THROWN(loadElf(fixture(QStringLiteral("yok.elf"))), ElfError);
    }

    void planReadsMergesNeighbours()
    {
        const auto symbols = loadElf(fixture(QStringLiteral("sample_gcc14.elf")));
        std::vector<Leaf> leaves;
        for (const char *p : {"g_u8", "g_u32", "g_motor.pos.y"})
            leaves.push_back(*symbols->find(QLatin1String(p))->toLeaf());
        std::vector<ReadBlock> blocks;
        std::vector<Placement> placement;
        planReads(leaves, &blocks, &placement, 32);
        QCOMPARE(blocks.size(), size_t(2)); // g_u8 + g_u32 together, g_motor.pos.y far away
        QVERIFY((placement[0] == Placement{0, 0}));
        QVERIFY((placement[1] == Placement{0, 8}));
    }

    void wordProbeHandlesUnalignedReads()
    {
        // A fake word probe over a memory image: checks alignment and 1 KB splitting.
        class FakeWordProbe : public WordProbe {
        public:
            QByteArray memory;
            int calls = 0;
            void open() override {}
            void close() override {}

        protected:
            void readWords(quint32 address, quint32 byteCount, char *out) override
            {
                ++calls;
                QVERIFY(address % 4 == 0 && byteCount % 4 == 0);
                QVERIFY((address & ~0x3FFu) == ((address + byteCount - 1) & ~0x3FFu));
                std::memcpy(out, memory.constData() + address, byteCount);
            }
        } probe;
        probe.memory.resize(4096);
        for (int i = 0; i < probe.memory.size(); ++i)
            probe.memory[i] = char(i * 7);
        QCOMPARE(probe.read(1, 3), probe.memory.mid(1, 3));
        QCOMPARE(probe.read(1021, 10), probe.memory.mid(1021, 10));
        QCOMPARE(probe.calls, 3); // the second read crosses 0x400
    }

    void pythonCompatibleNumbers()
    {
        QCOMPARE(pythonRepr(-2.718281828459045), QStringLiteral("-2.718281828459045"));
        QCOMPARE(pythonRepr(2.0), QStringLiteral("2.0"));
        QCOMPARE(pythonRepr(0.0), QStringLiteral("0.0"));
        QCOMPARE(pythonRepr(-0.0), QStringLiteral("-0.0"));
        QCOMPARE(pythonRepr(0.1), QStringLiteral("0.1"));
        QCOMPARE(pythonRepr(1e-4), QStringLiteral("0.0001"));
        QCOMPARE(pythonRepr(1e-5), QStringLiteral("1e-05"));
        QCOMPARE(pythonRepr(1.5e-7), QStringLiteral("1.5e-07"));
        QCOMPARE(pythonRepr(1e15), QStringLiteral("1000000000000000.0"));
        QCOMPARE(pythonRepr(1e16), QStringLiteral("1e+16"));
        QCOMPARE(pythonRepr(123456.789), QStringLiteral("123456.789"));
        QCOMPARE(pythonRepr(1e100), QStringLiteral("1e+100"));
        Leaf f32;
        f32.isFloat = true;
        f32.readSize = 4;
        QCOMPARE(formatCsvValue(f32, Value::fromFloat(double(3.14159f)), CsvStyle::Standard), QStringLiteral("3.14159012"));
        QCOMPARE(formatCsvValue(f32, Value::fromFloat(1e9), CsvStyle::Standard), QStringLiteral("1e+09"));
        QCOMPARE(formatCsvValue(f32, Value::fromFloat(0.5), CsvStyle::ExcelTr), QStringLiteral("0,5"));
        QCOMPARE(f32.format(Value::fromFloat(1e-5)), QStringLiteral("1e-05"));
    }

    void samplerWritesCsv()
    {
        const QString path = fixture(QStringLiteral("sample_gcc14.elf"));
        const auto symbols = loadElf(path);
        const QStringList paths = {QStringLiteral("g_i16"), QStringLiteral("g_f32"), QStringLiteral("g_motor.flags.d"),
                                   QStringLiteral("tick::s_calls")};
        std::vector<Leaf> leaves;
        for (const QString &p : paths)
            leaves.push_back(*symbols->find(p)->toLeaf());
        QTemporaryDir tmp;
        const QString csv = tmp.filePath(QStringLiteral("log.csv"));
        Sampler sampler(std::make_unique<SimProbe>(path), leaves, 0.005, csv);
        sampler.start();
        QThread::msleep(300);
        sampler.stop();
        QCOMPARE(int(sampler.state()), int(Sampler::State::Stopped));
        QVERIFY2(sampler.samples() > 10, qPrintable(QString::number(sampler.samples())));
        const QStringList lines = readLines(csv);
        QCOMPARE(lines[0], QStringLiteral("time_s,") + paths.join(QLatin1Char(',')));
        QCOMPARE(qint64(lines.size() - 1), sampler.samples());
        QCOMPARE(lines[1].section(QLatin1Char(','), 1), QStringLiteral("-30000,3.14159012,-20,5"));
        const std::vector<Value> latest = sampler.latest();
        QCOMPARE(latest[0].i, qint64(-30000));
        QCOMPARE(latest[2].i, qint64(-20));
        QCOMPARE(latest[3].u, quint64(5));
        QVERIFY(std::fabs(latest[1].f - 3.14159) < 1e-5);
        // 5 ms period: the precise sleeper keeps the rate close to 200 Hz
        QVERIFY2(sampler.rateHz() > 120, qPrintable(QString::number(sampler.rateHz())));

        // Every sample is handed to the plot once, with the CSV time stamp
        std::vector<double> times, values;
        sampler.takeSamples(&times, &values);
        QCOMPARE(qint64(times.size()), sampler.samples());
        QCOMPARE(values.size(), times.size() * leaves.size());
        QCOMPARE(QString::number(times[0], 'f', 6), lines[1].section(QLatin1Char(','), 0, 0));
        QVERIFY(std::is_sorted(times.begin(), times.end()));
        QCOMPARE(values[0], -30000.0);
        QVERIFY(std::fabs(values[1] - 3.14159) < 1e-5);
        QCOMPARE(values[2], -20.0);
        QCOMPARE(values[3], 5.0);
        sampler.takeSamples(&times, &values);
        QVERIFY(times.empty() && values.empty());
    }

    void historyKeepsAndDropsSamples()
    {
        History h(2, 20); // 10 samples of 2 columns
        QCOMPARE(h.maxSamples(), size_t(10));
        QVERIFY(h.empty());
        QCOMPARE(h.nearest(1.0), size_t(0));
        h.append({0.0, 0.1, 0.2}, {1, 10, 2, 20, 3, 30});
        QCOMPARE(h.size(), size_t(3));
        QCOMPARE(h.value(0, 1), 2.0);
        QCOMPARE(h.value(1, 2), 30.0);
        QCOMPARE(h.lowerBound(0.1), size_t(1));
        QCOMPARE(h.upperBound(0.1), size_t(2));
        QCOMPARE(h.lowerBound(5.0), size_t(3));
        QCOMPARE(h.nearest(-1.0), size_t(0));
        QCOMPARE(h.nearest(0.14), size_t(1));
        QCOMPARE(h.nearest(0.16), size_t(2));
        QCOMPARE(h.nearest(9.0), size_t(2));
        QCOMPARE(h.nearest(0.05), size_t(0)); // a tie goes to the earlier sample
        // A short value list only appends whole samples
        h.append({0.3, 0.4}, {4, 40, 5});
        QCOMPARE(h.size(), size_t(4));

        // Beyond the limit the oldest samples go, columns stay aligned
        std::vector<double> t, v;
        for (int k = 4; k < 12; ++k) {
            t.push_back(k * 0.1);
            v.push_back(k + 1);
            v.push_back((k + 1) * 10);
        }
        h.append(t, v);
        QVERIFY(h.size() <= h.maxSamples());
        QVERIFY(h.dropped() > 0);
        QCOMPARE(qint64(h.size()) + h.dropped(), qint64(12));
        QCOMPARE(h.time(h.size() - 1), 11 * 0.1);
        QCOMPARE(h.value(0, h.size() - 1), 12.0);
        QCOMPARE(h.value(1, 0), h.value(0, 0) * 10);

        h.reset(3);
        QVERIFY(h.empty());
        QCOMPARE(h.columns(), 3);
        QCOMPARE(h.dropped(), qint64(0));
    }

    void excelTrFormat()
    {
        const QString path = fixture(QStringLiteral("sample_gcc14.elf"));
        const auto symbols = loadElf(path);
        std::vector<Leaf> leaves{*symbols->find(QStringLiteral("g_f64"))->toLeaf()};
        QTemporaryDir tmp;
        const QString csv = tmp.filePath(QStringLiteral("log.csv"));
        Sampler sampler(std::make_unique<SimProbe>(path), leaves, 0.01, csv, CsvStyle::ExcelTr);
        sampler.start();
        QThread::msleep(100);
        sampler.stop();
        bool bom = false;
        const QStringList lines = readLines(csv, &bom);
        QVERIFY(bom);
        QCOMPARE(lines[0], QStringLiteral("time_s;g_f64"));
        QVERIFY2(lines[1].endsWith(QStringLiteral(";-2,718281828459045")), qPrintable(lines[1]));
        QVERIFY2(lines[1].contains(QLatin1Char(',')) && !lines[1].contains(QLatin1Char('.')), qPrintable(lines[1]));
    }

    void probeFailureIsReported()
    {
        const auto symbols = loadElf(fixture(QStringLiteral("sample_gcc14.elf")));
        QTemporaryDir tmp;
        Sampler sampler(std::make_unique<BrokenProbe>(), {*symbols->find(QStringLiteral("g_u8"))->toLeaf()}, 0.001,
                        tmp.filePath(QStringLiteral("x.csv")));
        sampler.start();
        QElapsedTimer t;
        t.start();
        while (sampler.active() && t.elapsed() < 3000)
            QThread::msleep(10);
        QCOMPARE(int(sampler.state()), int(Sampler::State::Error));
        QVERIFY(sampler.error().contains(QStringLiteral("USB kesildi")));
    }

    void openFailureIsReported()
    {
        const auto symbols = loadElf(fixture(QStringLiteral("sample_gcc14.elf")));
        QTemporaryDir tmp;
        Sampler sampler(std::make_unique<SimProbe>(fixture(QStringLiteral("yok.elf"))),
                        {*symbols->find(QStringLiteral("g_u8"))->toLeaf()}, 0.01, tmp.filePath(QStringLiteral("x.csv")));
        sampler.start();
        sampler.stop(3.0);
        QCOMPARE(int(sampler.state()), int(Sampler::State::Error));
        QVERIFY(!sampler.error().isEmpty());
    }

    void probeListingDoesNotCrash()
    {
        QStringList warnings;
        const std::vector<ProbeInfo> probes = listProbes(true, &warnings);
        QVERIFY(!probes.empty());
        QCOMPARE(probes.back().uniqueId, SIM_ID);
        for (const ProbeInfo &p : probes)
            qInfo("probe: %s", qPrintable(p.description));
        for (const QString &w : warnings)
            qInfo("warning: %s", qPrintable(w));
    }
};

QTEST_GUILESS_MAIN(CoreTest)
#include "test_core.moc"
