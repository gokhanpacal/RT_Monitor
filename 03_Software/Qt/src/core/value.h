#pragma once

#include <QtGlobal>

#include <limits>

namespace rtm {

// One decoded sample: a signed or unsigned integer, a floating point number, or nothing yet.
struct Value {
    enum Kind : quint8 { Empty, Signed, Unsigned, Float };

    Kind kind = Empty;
    union {
        qint64 i;
        quint64 u;
        double f;
    };

    Value() : u(0) {}
    static Value fromSigned(qint64 v) { Value r; r.kind = Signed; r.i = v; return r; }
    static Value fromUnsigned(quint64 v) { Value r; r.kind = Unsigned; r.u = v; return r; }
    static Value fromFloat(double v) { Value r; r.kind = Float; r.f = v; return r; }

    bool isEmpty() const { return kind == Empty; }

    // The number as a double (for the plot); NaN when empty.
    double toDouble() const
    {
        switch (kind) {
        case Signed: return double(i);
        case Unsigned: return double(u);
        case Float: return f;
        default: return std::numeric_limits<double>::quiet_NaN();
        }
    }

    // The integer value as a signed 64-bit number, if it fits (for enum name lookups).
    bool toInt64(qint64 *out) const
    {
        if (kind == Signed) { *out = i; return true; }
        if (kind == Unsigned && u <= quint64(INT64_MAX)) { *out = qint64(u); return true; }
        return false;
    }
};

} // namespace rtm
