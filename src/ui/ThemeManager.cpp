#include "ThemeManager.h"

#include <QApplication>
#include <QFile>

namespace Buster {

ThemeManager::ThemeManager(QObject *parent) : QObject(parent)
{
}

void ThemeManager::applyTheme(const QString &themeName)
{
    QString styleSheet = loadStyleSheet(themeName);
    if (!styleSheet.isEmpty()) {
        qApp->setStyleSheet(styleSheet);
        emit themeChanged(themeName);
    }
}

QStringList ThemeManager::availableThemes() const
{
    return {"dark", "light", "midnight", "ayu"};
}

QString ThemeManager::loadStyleSheet(const QString &themeName) const
{
    if (themeName == "dark") {
        return R"(
            QWidget { background-color: #1e1e1e; color: #cccccc; }
            QPushButton { background-color: #0e639c; color: white; border: none;
                          padding: 8px 16px; border-radius: 4px; }
            QPushButton:hover { background-color: #1177bb; }
            QLineEdit { background-color: #3c3c3c; color: white; border: 1px solid #555;
                        padding: 6px; border-radius: 4px; }
        )";
    } else if (themeName == "light") {
        return R"(
            QWidget { background-color: #f5f5f5; color: #333333; }
            QPushButton { background-color: #0078d4; color: white; border: none;
                          padding: 8px 16px; border-radius: 4px; }
            QPushButton:hover { background-color: #106ebe; }
            QLineEdit { background-color: white; color: #333333; border: 1px solid #ccc;
                        padding: 6px; border-radius: 4px; }
        )";
    }

    return {};
}

}
