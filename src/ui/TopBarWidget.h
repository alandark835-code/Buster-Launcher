#pragma once

#include <QWidget>

namespace Buster {

class TopBarWidget : public QWidget
{
    Q_OBJECT

public:
    explicit TopBarWidget(QWidget *parent = nullptr);

private:
    void setupUI();
};

}
