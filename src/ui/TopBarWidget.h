#pragma once

#include <QWidget>

class TopBarWidget : public QWidget
{
    Q_OBJECT

public:
    explicit TopBarWidget(QWidget *parent = nullptr);

private:
    void setupUI();
};
