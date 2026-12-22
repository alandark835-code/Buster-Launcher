#include "ModuleRegistry.h"

#include <QDebug>

namespace Buster {

ModuleRegistry::ModuleRegistry(QObject *parent) : QObject(parent)
{
}

ModuleRegistry::~ModuleRegistry()
{
    shutdownAll();
}

bool ModuleRegistry::registerModule(const QString &name, std::shared_ptr<IModule> module)
{
    if (m_modules.contains(name)) {
        qWarning() << "Module" << name << "is already registered";
        return false;
    }

    if (!module) {
        qWarning() << "Cannot register null module" << name;
        return false;
    }

    m_modules.insert(name, module);
    m_initialized.insert(name, false);

    emit moduleRegistered(name);
    qInfo() << "Registered module:" << name << "version:" << module->version();
    return true;
}

std::shared_ptr<IModule> ModuleRegistry::getModule(const QString &name) const
{
    return m_modules.value(name, nullptr);
}

bool ModuleRegistry::hasModule(const QString &name) const
{
    return m_modules.contains(name);
}

QStringList ModuleRegistry::moduleNames() const
{
    return m_modules.keys();
}

QList<QString> ModuleRegistry::resolveDependencyOrder() const
{
    // Topological sort based on module dependencies
    QList<QString> result;
    QMap<QString, int> visited; // 0 = unvisited, 1 = visiting, 2 = visited

    std::function<bool(const QString&)> visit = [&](const QString &name) -> bool {
        if (visited.value(name, 0) == 2) return true;
        if (visited.value(name, 0) == 1) {
            qWarning() << "Circular dependency detected involving" << name;
            return false;
        }

        visited[name] = 1;

        auto module = m_modules.value(name);
        if (module) {
            for (const QString &dep : module->dependencies()) {
                if (m_modules.contains(dep)) {
                    if (!visit(dep)) return false;
                }
            }
        }

        visited[name] = 2;
        result.append(name);
        return true;
    };

    for (const QString &name : m_modules.keys()) {
        if (visited.value(name, 0) == 0) {
            if (!visit(name)) return {};
        }
    }

    return result;
}

bool ModuleRegistry::initializeAll()
{
    QList<QString> order = resolveDependencyOrder();
    if (order.isEmpty() && !m_modules.isEmpty()) {
        qCritical() << "Failed to resolve module dependency order";
        return false;
    }

    for (const QString &name : order) {
        auto module = m_modules.value(name);
        if (!module) continue;

        if (m_initialized.value(name, false)) continue;

        qInfo() << "Initializing module:" << name;
        if (!module->initialize()) {
            qCritical() << "Failed to initialize module:" << name;
            emit moduleError(name, "Initialization failed");
            return false;
        }

        m_initialized[name] = true;
        emit moduleInitialized(name);
    }

    return true;
}

void ModuleRegistry::shutdownAll()
{
    // Shutdown in reverse order
    QList<QString> order = resolveDependencyOrder();
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        auto module = m_modules.value(*it);
        if (module && m_initialized.value(*it, false)) {
            qInfo() << "Shutting down module:" << *it;
            module->shutdown();
            m_initialized[*it] = false;
        }
    }
}

} // namespace Buster
