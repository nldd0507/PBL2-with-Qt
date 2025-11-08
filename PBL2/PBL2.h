#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_PBL2.h"

#include "publisher.h"
#include "game.h"

class PBL2 : public QMainWindow
{
    Q_OBJECT

public:
    PBL2(QWidget* parent = nullptr);
    ~PBL2();

private slots:
    void on_loginButton_clicked();
private:
    Ui::PBL2Class ui;

    void loadInitialData();
};

