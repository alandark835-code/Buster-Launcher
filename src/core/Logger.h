#pragma once

#include <QObject>
#include <QString>
#include <QFile>
#include <QMutex>
#include <QLogLevel>

namespace Buster {

class Logger : public QObject
{
    Q_OBJECT

public:
    enum Level {
        Debug,
        Info,
        Warning,
        Error,
        Critical
    };

    explicit Logger(QObject *parent = nullptr);
    ~Logger() override;

    // Initialize logging system
    bool initialize(const QString &logPath = QString(), Level minLevel = Info);

    // Log methods
    void debug(const QString &message);
    void info(const QString &message);
    void warning(const QString &message);
    void error(const QString &message);
    void critical(const QString &message);

    // Set minimum level
    void setMinLevel(Level level) { m_minLevel = level; }
    Level minLevel() const { return m_minLevel; }

    // Flush logs to disk
    void flush();

signals:
    void logMessage(Level level, const QString &message);

private:
    QString m_logPath;
    QFile m_logFile;
    Level m_minLevel = Info;
    QMutex m_mutex;

    void writeLog(Level level, const QString &message);
    QString levelToString(Level level) const;
};

} // namespace Buster
