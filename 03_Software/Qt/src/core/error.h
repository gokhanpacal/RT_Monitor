#pragma once

#include <QByteArray>
#include <QString>

#include <exception>
#include <utility>

namespace rtm {

// Base of the errors the core throws. The message is meant for the user, in the UI language
// of the moment it was thrown (QCoreApplication::translate).
class Error : public std::exception {
public:
    explicit Error(QString message) : m_message(std::move(message)), m_utf8(m_message.toUtf8()) {}
    const char *what() const noexcept override { return m_utf8.constData(); }
    const QString &message() const { return m_message; }

private:
    QString m_message;
    QByteArray m_utf8;
};

class ElfError : public Error {
public:
    using Error::Error;
};

class ProbeError : public Error {
public:
    using Error::Error;
};

// Message of any exception, for showing to the user.
inline QString errorText(const std::exception &e)
{
    if (auto *err = dynamic_cast<const Error *>(&e))
        return err->message();
    return QString::fromUtf8(e.what());
}

} // namespace rtm
