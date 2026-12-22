#include "TaskManager.h"

#include <QtConcurrent/QtConcurrent>

namespace Buster {

TaskManager::TaskManager(QObject *parent) : QObject(parent)
{
}

TaskManager::~TaskManager()
{
    cancelAll();
    waitForAll();
}

void TaskManager::cancelAll()
{
    for (auto *watcher : m_watchers) {
        watcher->future().cancel();
    }
}

void TaskManager::waitForAll()
{
    for (auto *watcher : m_watchers) {
        watcher->future().waitForFinished();
    }
}

} // namespace Buster
