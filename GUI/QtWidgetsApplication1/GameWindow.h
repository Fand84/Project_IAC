#pragma once

#include "../../Core/Game.h"
#include <QtWidgets/QMainWindow>
#include <QElapsedTimer>
#include "ui_GameWindow.h"

class GameWindow : public QMainWindow
{
    Q_OBJECT

public:
    GameWindow(QWidget* parent = nullptr);
    ~GameWindow();

private:
    Ui::GameWindowClass ui;
    Game game_;
    QElapsedTimer gameClock_;
};