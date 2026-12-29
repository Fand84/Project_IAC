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

    // Computer energy: same rules as the player
    // (starts at 6, +1 per second, max 10)
    double energieAI_{ 6.0 };
};