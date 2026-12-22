#pragma once

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>

namespace Buster {

class DatabaseManager : public QObject
{
    Q_OBJECT

public:
    explicit DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager() override;

    // Initialize database
    bool initialize(const QString &dbPath = QString());

    // Run migrations
    bool migrate();

    // Execute a query
    QSqlQuery executeQuery(const QString &query, const QVariantList &params = {});

    // Check if database is open
    bool isOpen() const;

    // Close database
    void close();

    // Get database connection name
    QString connectionName() const { return m_connectionName; }

signals:
    void databaseOpened();
    void databaseClosed();
    void migrationCompleted(int fromVersion, int toVersion);
    void errorOccurred(const QString &message);

private:
    QString m_connectionName;
    QString m_dbPath;
    int m_schemaVersion = 0;

    bool createTables();
    bool runMigration(int version);
};

} // namespace Buster
