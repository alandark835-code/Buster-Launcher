#include "MainWindow.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStatusBar>
#include <QCloseEvent>
#include <QMessageBox>
#include <QDebug>

#include "SidebarWidget.h"
#include "TopBarWidget.h"
#include "ThemeManager.h"

namespace Buster {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_sidebar(nullptr)
    , m_topBar(nullptr)
    , m_contentArea(nullptr)
    , m_themeManager(nullptr)
{
    setWindowTitle("Buster Launcher");
    setMinimumSize(1024, 600);
    resize(1280, 720);
}

MainWindow::~MainWindow()
{
    saveSettings();
}

bool MainWindow::initialize()
{
    qInfo() << "Initializing Buster Launcher...";

    // Initialize core services
    m_logger = std::make_unique<Logger>(this);
    if (!m_logger->initialize()) {
        qCritical() << "Failed to initialize logger";
        return false;
    }
    m_logger->info("Logger initialized");

    m_configManager = std::make_unique<ConfigManager>(this);
    if (!m_configManager->initialize()) {
        m_logger->error("Failed to initialize config manager");
        return false;
    }
    m_logger->info("Config manager initialized");

    m_databaseManager = std::make_unique<DatabaseManager>(this);
    if (!m_databaseManager->initialize()) {
        m_logger->error("Failed to initialize database");
        return false;
    }
    m_logger->info("Database initialized");

    m_moduleRegistry = std::make_unique<ModuleRegistry>(this);
    m_taskManager = std::make_unique<TaskManager>(this);

    // Setup UI
    setupUI();
    setupConnections();
    loadSettings();

    // Apply theme
    m_themeManager = new ThemeManager(this);
    QString theme = m_configManager->getValue("theme", "dark").toString();
    m_themeManager->applyTheme(theme);

    m_logger->info("Buster Launcher initialized successfully");
    return true;
}

void MainWindow::setupUI()
{
    // Central widget with hybrid layout: sidebar + top bar + content
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Top bar
    m_topBar = new TopBarWidget(centralWidget);
    mainLayout->addWidget(m_topBar);

    // Middle section: sidebar + content
    QWidget *middleWidget = new QWidget(centralWidget);
    QHBoxLayout *middleLayout = new QHBoxLayout(middleWidget);
    middleLayout->setContentsMargins(0, 0, 0, 0);
    middleLayout->setSpacing(0);

    // Sidebar
    m_sidebar = new SidebarWidget(middleWidget);
    middleLayout->addWidget(m_sidebar);

    // Content area
    m_contentArea = new QStackedWidget(middleWidget);
    middleLayout->addWidget(m_contentArea);

    mainLayout->addWidget(middleWidget, 1);

    setCentralWidget(centralWidget);

    // Add placeholder pages to content area
    QWidget *homePage = new QWidget();
    homePage->setStyleSheet("background-color: #1e1e1e;");
    m_contentArea->addWidget(homePage);

    QWidget *libraryPage = new QWidget();
    libraryPage->setStyleSheet("background-color: #2d2d2d;");
    m_contentArea->addWidget(libraryPage);

    QWidget *settingsPage = new QWidget();
    settingsPage->setStyleSheet("background-color: #1e1e1e;");
    m_contentArea->addWidget(settingsPage);

    // Status bar
    statusBar()->showMessage("Listo");
}

void MainWindow::setupConnections()
{
    connect(m_sidebar, &SidebarWidget::sectionChanged,
            this, [this](int index) {
                m_contentArea->setCurrentIndex(index);
            });
}

void MainWindow::loadSettings()
{
    int width = m_configManager->getValue("window_width", 1280).toInt();
    int height = m_configManager->getValue("window_height", 720).toInt();
    bool maximized = m_configManager->getValue("window_maximized", false).toBool();

    resize(width, height);
    if (maximized) {
        showMaximized();
    }
}

void MainWindow::saveSettings()
{
    QSize size = this->size();
    m_configManager->setValue("window_width", size.width());
    m_configManager->setValue("window_height", size.height());
    m_configManager->setValue("window_maximized", isMaximized());
    m_configManager->saveToFile(m_configManager->getValue("config_path", "").toString());
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    saveSettings();

    // Shutdown modules
    if (m_moduleRegistry) {
        m_moduleRegistry->shutdownAll();
    }

    // Close database
    if (m_databaseManager) {
        m_databaseManager->close();
    }

    event->accept();
}

} // namespace Buster
