#include <QtTest/QtTest>

#include "../src/core/ConfigManager.h"
#include "../src/core/DatabaseManager.h"
#include "../src/core/Logger.h"
#include "../src/core/ModuleRegistry.h"

using namespace Buster;

class TestBusterCore : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    void testConfigManager();
    void testDatabaseManager();
    void testLogger();
    void testModuleRegistry();

private:
    ConfigManager *m_config;
    DatabaseManager *m_db;
    Logger *m_logger;
    ModuleRegistry *m_registry;
};

void TestBusterCore::initTestCase()
{
    m_config = new ConfigManager(this);
    m_db = new DatabaseManager(this);
    m_logger = new Logger(this);
    m_registry = new ModuleRegistry(this);
}

void TestBusterCore::cleanupTestCase()
{
    delete m_config;
    delete m_db;
    delete m_logger;
    delete m_registry;
}

void TestBusterCore::testConfigManager()
{
    QVERIFY(m_config != nullptr);

    // Test default values
    QCOMPARE(m_config->getValue("theme").toString(), QString("dark"));
    QCOMPARE(m_config->getValue("language").toString(), QString("es"));
    QCOMPARE(m_config->getValue("window_width").toInt(), 1280);

    // Test set/get
    m_config->setValue("test_key", "test_value");
    QCOMPARE(m_config->getValue("test_key").toString(), QString("test_value"));
    QVERIFY(m_config->hasKey("test_key"));

    // Test remove
    m_config->removeValue("test_key");
    QVERIFY(!m_config->hasKey("test_key"));
}

void TestBusterCore::testDatabaseManager()
{
    QVERIFY(m_db != nullptr);

    // Initialize with in-memory database for testing
    QVERIFY(m_db->initialize(":memory:"));
    QVERIFY(m_db->isOpen());

    // Test a simple query
    QSqlQuery query = m_db->executeQuery("SELECT name FROM sqlite_master WHERE type='table'");
    QVERIFY(query.isActive());
}

void TestBusterCore::testLogger()
{
    QVERIFY(m_logger != nullptr);

    QVERIFY(m_logger->initialize("", Logger::Debug));

    // These should not crash
    m_logger->debug("Test debug message");
    m_logger->info("Test info message");
    m_logger->warning("Test warning message");
    m_logger->error("Test error message");
}

void TestBusterCore::testModuleRegistry()
{
    QVERIFY(m_registry != nullptr);

    QVERIFY(m_registry->moduleNames().isEmpty());

    // Registry should be able to resolve empty dependency graph
    QVERIFY(m_registry->initializeAll());
}

QTEST_MAIN(TestBusterCore)
#include "TestBusterCore.moc"
