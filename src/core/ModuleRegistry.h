#pragma once

#include <QObject>
#include <QMap>
#include <QList>
#include <memory>

#include "../modules/ModuleInterface.h"

namespace Buster {

class ModuleRegistry : public QObject
{
    Q_OBJECT

public:
    explicit ModuleRegistry(QObject *parent = nullptr);
    ~ModuleRegistry() override;

    // Register a module
    bool registerModule(const QString &name, std::shared_ptr<IModule> module);

    // Get a module by name
    std::shared_ptr<IModule> getModule(const QString &name) const;

    // Check if module is registered
    bool hasModule(const QString &name) const;

    // Get all registered module names
    QStringList moduleNames() const;

    // Initialize all modules in dependency order
    bool initializeAll();

    // Shutdown all modules
    void shutdownAll();

signals:
    void moduleRegistered(const QString &name);
    void moduleInitialized(const QString &name);
    void moduleError(const QString &name, const QString &message);

private:
    QMap<QString, std::shared_ptr<IModule>> m_modules;
    QMap<QString, bool> m_initialized;

    // Resolve dependency order using topological sort
    QList<QString> resolveDependencyOrder() const;
};

} // namespace Buster
