#include "ConfigManager.h"

#include <QDebug>
#include <QFile>
#include <QDir>
#include <QStandardPaths>

namespace Buster {

ConfigManager::ConfigManager(QObject *parent) : QObject(parent)
{
    ensureDefaults();
}

ConfigManager::~ConfigManager()
{
    if (!m_configPath.isEmpty()) {
        saveToFile(m_configPath);
    }
}

void ConfigManager::ensureDefaults()
{
    m_config["schema_version"] = m_schemaVersion;
    m_config["theme"] = "dark";
    m_config["language"] = "es";
    m_config["window_width"] = 1280;
    m_config["window_height"] = 720;
    m_config["window_maximized"] = false;
    m_config["library_view_mode"] = "grid";
    m_config["library_items_per_row"] = 6;
}

bool ConfigManager::initialize(const QString &configPath)
{
    QString path = configPath;
    if (path.isEmpty()) {
        QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
        QDir().mkpath(configDir);
        path = configDir + "/config.json";
    }

    m_configPath = path;
    return loadFromFile(path);
}

bool ConfigManager::loadFromFile(const QString &filePath)
{
    QFile file(filePath);
    if (!file.exists()) {
        qInfo() << "Config file does not exist, using defaults:" << filePath;
        m_configPath = filePath;
        return true;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Cannot open config file:" << filePath;
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    if (error.error != QJsonParseError::NoError) {
        qWarning() << "JSON parse error:" << error.errorString();
        return false;
    }

    if (!doc.isObject()) {
        qWarning() << "Config root is not a JSON object";
        return false;
    }

    m_config = doc.object();
    m_configPath = filePath;

    emit configurationLoaded();
    qInfo() << "Configuration loaded from" << filePath;
    return true;
}

bool ConfigManager::saveToFile(const QString &filePath) const
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "Cannot write config file:" << filePath;
        return false;
    }

    QJsonDocument doc(m_config);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    qInfo() << "Configuration saved to" << filePath;
    return true;
}

QVariant ConfigManager::getValue(const QString &key, const QVariant &defaultValue) const
{
    if (m_config.contains(key)) {
        return m_config.value(key).toVariant();
    }
    return defaultValue;
}

void ConfigManager::setValue(const QString &key, const QVariant &value)
{
    m_config[key] = QJsonValue::fromVariant(value);
    emit valueChanged(key, value);
}

void ConfigManager::removeValue(const QString &key)
{
    m_config.remove(key);
}

bool ConfigManager::hasKey(const QString &key) const
{
    return m_config.contains(key);
}

QStringList ConfigManager::allKeys() const
{
    return m_config.keys();
}

void ConfigManager::clear()
{
    m_config = QJsonObject();
    ensureDefaults();
}

} // namespace Buster
