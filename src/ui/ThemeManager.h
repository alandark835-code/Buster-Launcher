#pragma once

#include <QObject>
#include <QString>

namespace Buster {

class ThemeManager : public QObject
{
    Q_OBJECT

public:
    explicit ThemeManager(QObject *parent = nullptr);

    void applyTheme(const QString &themeName);
    QStringList availableThemes() const;

signals:
    void themeChanged(const QString &themeName);

private:
    QString loadStyleSheet(const QString &themeName) const;
};

}
