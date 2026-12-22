#include "DatabaseManager.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QDir>
#include <QStandardPaths>

namespace Buster {

DatabaseManager::DatabaseManager(QObject *parent)
    : QObject(parent)
    , m_connectionName("buster_launcher_db")
{
}

DatabaseManager::~DatabaseManager()
{
    close();
}

bool DatabaseManager::initialize(const QString &dbPath)
{
    QString path = dbPath;
    if (path.isEmpty()) {
        QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(dataDir);
        path = dataDir + "/buster.db";
    }

    m_dbPath = path;

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", m_connectionName);
    db.setDatabaseName(path);

    if (!db.open()) {
        qCritical() << "Failed to open database:" << db.lastError().text();
        emit errorOccurred(db.lastError().text());
        return false;
    }

    qInfo() << "Database opened:" << path;
    emit databaseOpened();

    // Run migrations
    if (!migrate()) {
        qCritical() << "Database migration failed";
        return false;
    }

    return true;
}

bool DatabaseManager::migrate()
{
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);

    // Check current schema version
    QSqlQuery versionQuery(db);
    versionQuery.prepare("SELECT value FROM schema_version WHERE key = 'version'");
    if (versionQuery.exec() && versionQuery.next()) {
        m_schemaVersion = versionQuery.value(0).toInt();
    } else {
        // Create schema_version table if not exists
        QSqlQuery createVersion(db);
        createVersion.exec("CREATE TABLE IF NOT EXISTS schema_version (key TEXT PRIMARY KEY, value INTEGER)");
        createVersion.exec("INSERT OR IGNORE INTO schema_version (key, value) VALUES ('version', 0)");
        m_schemaVersion = 0;
    }

    qInfo() << "Current schema version:" << m_schemaVersion;

    // Run migrations up to current version
    const int TARGET_VERSION = 1;
    while (m_schemaVersion < TARGET_VERSION) {
        int nextVersion = m_schemaVersion + 1;
        qInfo() << "Running migration to version" << nextVersion;

        if (!runMigration(nextVersion)) {
            qCritical() << "Migration to version" << nextVersion << "failed";
            return false;
        }

        m_schemaVersion = nextVersion;
        emit migrationCompleted(nextVersion - 1, nextVersion);
    }

    return true;
}

bool DatabaseManager::runMigration(int version)
{
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);

    db.transaction();

    switch (version) {
    case 1:
        // Initial schema - create all tables
        if (!createTables()) {
            db.rollback();
            return false;
        }
        break;
    default:
        qWarning() << "Unknown migration version:" << version;
        db.rollback();
        return false;
    }

    // Update schema version
    QSqlQuery updateVersion(db);
    updateVersion.prepare("UPDATE schema_version SET value = ? WHERE key = 'version'");
    updateVersion.addBindValue(version);
    if (!updateVersion.exec()) {
        qWarning() << "Failed to update schema version:" << updateVersion.lastError().text();
        db.rollback();
        return false;
    }

    db.commit();
    qInfo() << "Migration to version" << version << "completed successfully";
    return true;
}

bool DatabaseManager::createTables()
{
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);

    // Games table
    QSqlQuery query(db);
    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS games (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            description TEXT,
            developer TEXT,
            publisher TEXT,
            genre TEXT,
            release_date TEXT,
            platform TEXT,
            store TEXT,
            executable_path TEXT,
            arguments TEXT,
            cover_path TEXT,
            banner_path TEXT,
            is_favorite INTEGER DEFAULT 0,
            is_hidden INTEGER DEFAULT 0,
            created_at TEXT DEFAULT CURRENT_TIMESTAMP,
            updated_at TEXT DEFAULT CURRENT_TIMESTAMP
        )
    )")) {
        qWarning() << "Failed to create games table:" << query.lastError().text();
        return false;
    }

    // Profiles table
    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS profiles (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL UNIQUE,
            avatar_path TEXT,
            is_active INTEGER DEFAULT 0,
            created_at TEXT DEFAULT CURRENT_TIMESTAMP
        )
    )")) {
        qWarning() << "Failed to create profiles table:" << query.lastError().text();
        return false;
    }

    // Play sessions table
    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS play_sessions (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            game_id INTEGER NOT NULL,
            profile_id INTEGER NOT NULL,
            start_time TEXT NOT NULL,
            end_time TEXT,
            duration_seconds INTEGER DEFAULT 0,
            FOREIGN KEY (game_id) REFERENCES games(id),
            FOREIGN KEY (profile_id) REFERENCES profiles(id)
        )
    )")) {
        qWarning() << "Failed to create play_sessions table:" << query.lastError().text();
        return false;
    }

    // Collections table
    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS collections (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            description TEXT,
            profile_id INTEGER,
            created_at TEXT DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (profile_id) REFERENCES profiles(id)
        )
    )")) {
        qWarning() << "Failed to create collections table:" << query.lastError().text();
        return false;
    }

    // Collection items table
    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS collection_items (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            collection_id INTEGER NOT NULL,
            game_id INTEGER NOT NULL,
            position INTEGER DEFAULT 0,
            FOREIGN KEY (collection_id) REFERENCES collections(id),
            FOREIGN KEY (game_id) REFERENCES games(id),
            UNIQUE(collection_id, game_id)
        )
    )")) {
        qWarning() << "Failed to create collection_items table:" << query.lastError().text();
        return false;
    }

    // Create indexes
    query.exec("CREATE INDEX IF NOT EXISTS idx_games_name ON games(name)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_games_platform ON games(platform)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_sessions_game ON play_sessions(game_id)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_sessions_profile ON play_sessions(profile_id)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_sessions_start ON play_sessions(start_time)");

    qInfo() << "All tables created successfully";
    return true;
}

QSqlQuery DatabaseManager::executeQuery(const QString &queryStr, const QVariantList &params)
{
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare(queryStr);

    for (const QVariant &param : params) {
        query.addBindValue(param);
    }

    if (!query.exec()) {
        qWarning() << "Query failed:" << query.lastError().text();
        emit errorOccurred(query.lastError().text());
    }

    return query;
}

bool DatabaseManager::isOpen() const
{
    return QSqlDatabase::database(m_connectionName).isOpen();
}

void DatabaseManager::close()
{
    if (isOpen()) {
        QString connName = m_connectionName;
        QSqlDatabase::database(connName).close();
        QSqlDatabase::removeDatabase(connName);
        emit databaseClosed();
        qInfo() << "Database closed";
    }
}

} // namespace Buster
