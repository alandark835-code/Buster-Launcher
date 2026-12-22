#include "TopBarWidget.h"

#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

TopBarWidget::TopBarWidget(QWidget *parent) : QWidget(parent)
{
    setupUI();
}

void TopBarWidget::setupUI()
{
    setFixedHeight(50);
    setStyleSheet(
        "TopBarWidget { background-color: #2d2d30; border-bottom: 1px solid #1e1e1e; }"
        "QLineEdit { background-color: #3c3c3c; color: white; border: none; "
        "border-radius: 4px; padding: 6px 12px; }"
        "QPushButton { background-color: transparent; color: #cccccc; border: none; "
        "padding: 6px 12px; }"
        "QPushButton:hover { background-color: #3c3c3c; border-radius: 4px; }"
    );

    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(10, 5, 10, 5);

    // Search box
    QLineEdit *searchBox = new QLineEdit(this);
    searchBox->setPlaceholderText("Buscar juegos...");
    searchBox->setFixedWidth(300);
    layout->addWidget(searchBox);

    layout->addStretch();

    // Quick action buttons
    QPushButton *profileBtn = new QPushButton("Perfil", this);
    QPushButton *notificationsBtn = new QPushButton("Notificaciones", this);
    QPushButton *themeBtn = new QPushButton("Tema", this);

    layout->addWidget(profileBtn);
    layout->addWidget(notificationsBtn);
    layout->addWidget(themeBtn);
}
