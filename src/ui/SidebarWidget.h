#pragma once

#include <QWidget>
#include <QListWidget>

namespace Buster {

class SidebarWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SidebarWidget(QWidget *parent = nullptr);

signals:
    void sectionChanged(int index);

private:
    QListWidget *m_list;

    void setupUI();
};

}
