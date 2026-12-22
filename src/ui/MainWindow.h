#pragma once

#include <QMainWindow>
#include <QStackedWidget>
#include <memory>

#include "../core/ModuleRegistry.h"
#include "../core/ConfigManager.h"
#include "../core/DatabaseManager.h"
#include "../core/Logger.h"
#include "../core/TaskManager.h"

namespace Buster {

class SidebarWidget;
class TopBarWidget;
class ThemeManager;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    // Initialize the application
    bool initialize();

    // Accessors for core services
    ModuleRegistry* moduleRegistry() { return m_moduleRegistry.get(); }
    ConfigManager* configManager() { return m_configManager.get(); }
    DatabaseManager* databaseManager() { return m_databaseManager.get(); }
    Logger* logger() { return m_logger.get(); }
    TaskManager* taskManager() { return m_taskManager.get(); }

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    // UI components
    SidebarWidget *m_sidebar;
    TopBarWidget *m_topBar;
    QStackedWidget *m_contentArea;
    ThemeManager *m_themeManager;

    // Core services
    std::unique_ptr<ModuleRegistry> m_moduleRegistry;
    std::unique_ptr<ConfigManager> m_configManager;
    std::unique_ptr<DatabaseManager> m_databaseManager;
    std::unique_ptr<Logger> m_logger;
    std::unique_ptr<TaskManager> m_taskManager;

    void setupUI();
    void setupConnections();
    void loadSettings();
    void saveSettings();
};

} // namespace Buster
