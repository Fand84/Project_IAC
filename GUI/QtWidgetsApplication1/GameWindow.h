#pragma once

#include "../../Core/Game.h"
#include <QtWidgets/QMainWindow>
#include <QElapsedTimer>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include "ui_GameWindow.h"

class GameWindow : public QMainWindow
{
    Q_OBJECT

public:
    GameWindow(QWidget* parent = nullptr);
    ~GameWindow();

private:
    // ---------- Setup (called once, from the constructor) ----------
    void pregatesteArena();
    void creeazaPagini();
    void creeazaPaginaStart();
    void creeazaPaginaFinal();
    void creeazaTimere();
    void conecteazaButoane();
    void adaugaScurtaturi();

    // ---------- Player actions ----------
    void plaseazaUnitateJucator(Lane banda);
    void apasaStart();
    void apasaRestart();
    void reseteazaMeci();

    // ---------- Game loop (gameTimer_, every 16 ms) ----------
    void actualizeazaJoc();
    void actualizeazaCartonase();
    void arataEcranFinal();

    // ---------- Computer AI (computerTimer_, every second) ----------
    void spawnComputerUnit();
    Lane alegeBandaAI() const;
    UnitType alegeUnitateAI(Lane banda) const;

    Ui::GameWindowClass ui;
    Game game_;
    QElapsedTimer gameClock_;

    // Computer energy: same rules as the player
    // (starts at 6, +1 per second, max 10)
    double energieAI_{ 6.0 };

    // AI state kept between two decisions
    bool bandaSusAI_{ true };   // which lane to pick when both are equal
    int tipUrmatorAI_{ 0 };     // next unit type in the default rotation

    // Pages: 0 = menu, 1 = game, 2 = end of match
    QStackedWidget* pagini_{ nullptr };
    QLabel* paginaStart_{ nullptr };
    QWidget* paginaJoc_{ nullptr };
    QLabel* paginaFinal_{ nullptr };

    // Widgets used after setup
    QPushButton* butonStart_{ nullptr };
    QPushButton* butonRestart_{ nullptr };
    QLabel* mesajFinal_{ nullptr };
    QLabel* detaliiFinal_{ nullptr };

    // Timers
    QTimer* gameTimer_{ nullptr };
    QTimer* computerTimer_{ nullptr };
};