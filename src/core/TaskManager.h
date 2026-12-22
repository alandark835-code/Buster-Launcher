#pragma once

#include <QObject>
#include <QThread>
#include <QFuture>
#include <QFutureWatcher>
#include <QtConcurrent/QtConcurrentRun>
#include <functional>

namespace Buster {

class TaskManager : public QObject
{
    Q_OBJECT

public:
    explicit TaskManager(QObject *parent = nullptr);
    ~TaskManager() override;

    // Run a task asynchronously
    template<typename Func>
    QFuture<void> runTask(Func &&func, const QString &name = QString());

    // Cancel all running tasks
    void cancelAll();

    // Wait for all tasks to complete
    void waitForAll();

signals:
    void taskStarted(const QString &name);
    void taskCompleted(const QString &name);
    void taskFailed(const QString &name, const QString &error);
    void taskCancelled(const QString &name);

private:
    QList<QFutureWatcher<void>*> m_watchers;
};

// Template implementation for running tasks
template<typename Func>
QFuture<void> TaskManager::runTask(Func &&func, const QString &name)
{
    QFuture<void> future = QtConcurrent::run([func]() { func(); });

    auto *watcher = new QFutureWatcher<void>(this);
    m_watchers.append(watcher);

    connect(watcher, &QFutureWatcher<void>::finished, this, [this, watcher, name]() {
        if (watcher->isCanceled()) {
            emit taskCancelled(name);
        } else {
            emit taskCompleted(name);
        }
        m_watchers.removeAll(watcher);
        watcher->deleteLater();
    });

    watcher->setFuture(future);
    emit taskStarted(name);

    return future;
}

} // namespace Buster
