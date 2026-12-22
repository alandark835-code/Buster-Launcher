#pragma once

#include <QObject>
#include <QJsonObject>
#include <QJsonDocument>
#include <QSettings>
#include <QString>

namespace Buster {

class ConfigManager : public QObject
{
    Q_OBJECT

public:
    explicit ConfigManager(QObject *parent = nullptr);
    ~ConfigManager() override;

    // Initialize configuration system
    bool initialize(const QString &configPath = QString());

    // Load configuration from JSON file
    bool loadFromFile(const QString &filePath);

    // Save configuration to JSON file
    bool saveToFile(const QString &filePath) const;

    // Get/Set values
    QVariant getValue(const QString &key, const QVariant &defaultValue = QVariant()) const;
    void setValue(const QString &key, const QVariant &value);

    // Remove a value
    void removeValue(const QString &key);

    // Check if key exists
    bool hasKey(const QString &key) const;

    // Get all keys
    QStringList allKeys() const;

    // Clear all configuration
    void clear();

    // Configuration schema version
    int schemaVersion() const { return m_schemaVersion; }

signals:
    void valueChanged(const QString &key, const QVariant &value);
    void configurationLoaded();
    void configurationSaved();

private:
    QJsonObject m_config;
    QString m_configPath;
    int m_schemaVersion = 1;

    void ensureDefaults();
};

} // namespace Buster
