#include "SidebarWidget.h"

#include <QVBoxLayout>
#include <QListWidgetItem>
#include <QIcon>

SidebarWidget::SidebarWidget(QWidget *parent) : QWidget(parent)
{
    setupUI();
}

void SidebarWidget::setupUI()
{
    setFixedWidth(200);
    setStyleSheet(
        "SidebarWidget { background-color: #252526; }"
        "QListWidget { background-color: transparent; border: none; }"
        "QListWidget::item { color: #cccccc; padding: 12px; }"
        "QListWidget::item:hover { background-color: #333333; }"
        "QListWidget::item:selected { background-color: #0e639c; color: white; }"
    );

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    m_list = new QListWidget(this);
    m_list->setIconSize(QSize(24, 24));

    // Add navigation items
    m_list->addItem(new QListWidgetItem(QIcon(":/icons/home.png"), "Inicio"));
    m_list->addItem(new QListWidgetItem(QIcon(":/icons/library.png"), "Biblioteca"));
    m_list->addItem(new QListWidgetItem(QIcon(":/icons/discover.png"), "Descubrir"));
    m_list->addItem(new QListWidgetItem(QIcon(":/icons/news.png"), "Noticias"));
    m_list->addItem(new QListWidgetItem(QIcon(":/icons/settings.png"), "Configuración"));

    layout->addWidget(m_list);

    connect(m_list, &QListWidget::currentRowChanged, this, &SidebarWidget::sectionChanged);
}
