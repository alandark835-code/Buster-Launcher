#include "Logger.h"

#include <QDebug>
#include <QDateTime>
#include <QDir>
#include <QStandardPaths>
#include <QTextStream>

namespace Buster {

Logger::Logger(QObject *parent) : QObject(parent)
{
}

Logger::~Logger()
{
    flush();
    if (m_logFile.isOpen()) {
        m_logFile.close();
    }
}

bool Logger::initialize(const QString &logPath, Level minLevel)
{
    m_minLevel = minLevel;

    QString path = logPath;
    if (path.isEmpty()) {
        QString logDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/logs";
        QDir().mkpath(logDir);
        path = logDir + "/buster_" + QDateTime::currentDateTime().toString("yyyyMMdd") + ".log";
    }

    m_logPath = path;
    m_logFile.setFileName(path);

    if (!m_logFile.open(QIODevice::Append | QIODevice::Text)) {
        qWarning() << "Cannot open log file:" << path;
        return false;
    }

    info("Logger initialized. Log file: " + path);
    return true;
}

void Logger::debug(const QString &message)
{
    if (m_minLevel <= Debug) writeLog(Debug, message);
}

void Logger::info(const QString &message)
{
    if (m_minLevel <= Info) writeLog(Info, message);
}

void Logger::warning(const QString &message)
{
    if (m_minLevel <= Warning) writeLog(Warning, message);
}

void Logger::error(const QString &message)
{
    if (m_minLevel <= Error) writeLog(Error, message);
}

void Logger::critical(const QString &message)
{
    if (m_minLevel <= Critical) writeLog(Critical, message);
}

void Logger::writeLog(Level level, const QString &message)
{
    QMutexLocker locker(&m_mutex);

    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
    QString levelStr = levelToString(level);
    QString logLine = QString("[%1] [%2] %3\n").arg(timestamp, levelStr, message);

    // Write to file
    if (m_logFile.isOpen()) {
        QTextStream stream(&m_logFile);
        stream << logLine;
        stream.flush();
    }

    // Also output to console in debug builds
    emit logMessage(level, message);
}

void Logger::flush()
{
    QMutexLocker locker(&m_mutex);
    if (m_logFile.isOpen()) {
        m_logFile.flush();
    }
}

QString Logger::levelToString(Level level) const
{
    switch (level) {
    case Debug: return "DEBUG";
    case Info: return "INFO";
    case Warning: return "WARN";
    case Error: return "ERROR";
    case Critical: return "CRITICAL";
    default: return "UNKNOWN";
    }
}

} // namespace Buster
