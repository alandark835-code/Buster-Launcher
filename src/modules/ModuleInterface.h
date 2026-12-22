#pragma once

#include <QObject>
#include <QVersionNumber>
#include <memory>

namespace Buster {

// Versioned module interface contract
// All modules must implement this interface
class IModule : public QObject
{
    Q_OBJECT

public:
    explicit IModule(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~IModule() = default;

    // Module identification
    virtual QString name() const = 0;
    virtual QString version() const = 0;
    virtual QString description() const = 0;

    // Lifecycle
    virtual bool initialize() = 0;
    virtual void shutdown() = 0;
    virtual bool isInitialized() const = 0;

    // Dependencies
    virtual QStringList dependencies() const { return {}; }

signals:
    void initialized();
    void shutdownCompleted();
    void errorOccurred(const QString &message);
};

} // namespace Buster

Q_DECLARE_INTERFACE(Buster::IModule, "com.busterlauncher.IModule/1.0")
