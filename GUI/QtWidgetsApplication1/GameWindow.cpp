#include "GameWindow.h"
#include <QShortcut>
#include <QKeySequence>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPixmap>
#include <QSizePolicy>
#include <QGraphicsDropShadowEffect>
#include <QColor>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QTimer>
#include <QIcon>
#include <algorithm>

GameWindow::GameWindow(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    // Move the unit panel over the arena
    ui.verticalLayout->removeWidget(ui.unitPanel);
    ui.unitPanel->setParent(ui.boardArea);

    ui.unitPanel->setStyleSheet(
        "QWidget#unitPanel { background: transparent; }"
    );

    ui.unitLayout->setContentsMargins(0, 0, 0, 0);
    ui.unitLayout->setSpacing(0);

    // Configure unit cards
    auto pregatesteCartonas = [](QPushButton* buton, const QString& imagine)
        {
            buton->setText("");
            buton->setFixedSize(90, 140);
            buton->setIcon(QIcon(imagine));
            buton->setIconSize(QSize(90, 140));
            buton->setCursor(Qt::PointingHandCursor);

            buton->setCheckable(true);
            buton->setAutoExclusive(true);

            buton->setStyleSheet(
                "QPushButton { background: transparent; border: none; padding: 0px; }"
                "QPushButton:checked { border: 2px solid #FFE7A0; border-radius: 10px; }"
                "QPushButton:disabled { opacity: 0.4; }"
            );
        };

    pregatesteCartonas(ui.soldatButton,
        ":/images/Cartonase/soldat.png");

    pregatesteCartonas(ui.tancButton,
        ":/images/Cartonase/cavaler.png");

    pregatesteCartonas(ui.arcasButton,
        ":/images/Cartonase/arcas.png");

    pregatesteCartonas(ui.cercetasButton,
        ":/images/Cartonase/cercetas.png");

    pregatesteCartonas(ui.magButton,
        ":/images/Cartonase/mag.png");

    ui.soldatButton->setChecked(true);
    ui.unitPanel->setFixedSize(465, 122);

    // Position unit cards in the bottom-right corner
    auto* layoutArena = new QVBoxLayout(ui.boardArea);
    layoutArena->setContentsMargins(0, 0, 10, 8);

    layoutArena->addStretch();

    auto* randCartonase = new QHBoxLayout();
    randCartonase->addStretch();
    randCartonase->addWidget(ui.unitPanel);

    layoutArena->addLayout(randCartonase);

    // Connect the board widget to the game
    ui.boardArea->setBoard(&game_.getBoard());
    ui.boardArea->setGame(&game_);

    // Spawn the selected unit type
    auto genereazaUnitate = [this](Lane banda)
        {
            if (game_.isGameOver())
                return;

            UnitType tip = UnitType::Soldat;

            if (ui.tancButton->isChecked())
                tip = UnitType::Tanc;
            else if (ui.arcasButton->isChecked())
                tip = UnitType::Arcas;
            else if (ui.cercetasButton->isChecked())
                tip = UnitType::Cercetas;
            else if (ui.magButton->isChecked())
                tip = UnitType::Mag;

            UnitStats stats = UnitStats::getDefaultsFor(tip);

            if (game_.spawnUnit(tip, PlayerSide::Player, banda, stats))
            {
                ui.energyWidget->setEnergy(
                    game_.getPlayerEnergy(),
                    game_.getMaxEnergy()
                );

                ui.boardArea->update();
            }
        };

    // Spawn units when a lane is clicked
    ui.boardArea->setOnLaneClicked(genereazaUnitate);

    ui.energyWidget->setEnergy(
        game_.getPlayerEnergy(),
        game_.getMaxEnergy()
    );

    // Set up the game pages
    auto* paginaJoc = takeCentralWidget();
    auto* pagini = new QStackedWidget(this);

    // Main menu
    auto* paginaStart = new QLabel();

    paginaStart->setPixmap(QPixmap(":/images/arena_meniu.png"));
    paginaStart->setScaledContents(true);
    paginaStart->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    auto* layoutStart = new QVBoxLayout(paginaStart);

    // Game title
    auto* titlu = new QLabel("CASTEL CRUSH");

    titlu->setAlignment(Qt::AlignCenter);

    titlu->setStyleSheet(
        "color: #FFE2A0;"
        "background: transparent;"
        "border: none;"
        "font-family: Georgia;"
        "font-size: 64px;"
        "font-weight: bold;"
    );

    auto* umbraTitlu = new QGraphicsDropShadowEffect(titlu);

    umbraTitlu->setBlurRadius(18);
    umbraTitlu->setOffset(2, 4);
    umbraTitlu->setColor(QColor(20, 10, 5, 230));

    titlu->setGraphicsEffect(umbraTitlu);

    // Start button
    auto* butonStart = new QPushButton("INCEPE JOCUL");

    butonStart->setFixedSize(360, 105);
    butonStart->setCursor(Qt::PointingHandCursor);

    butonStart->setStyleSheet(
        "QPushButton {"
        "border: none;"
        "border-image: url(:/images/buton_start_medieval.png);"
        "color: #FFE2A0;"
        "font-family: Georgia;"
        "font-size: 23px;"
        "font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "color: white;"
        "}"
    );

    // Arrange menu elements
    layoutStart->addStretch(3);
    layoutStart->addWidget(titlu, 0, Qt::AlignHCenter);
    layoutStart->addSpacing(140);
    layoutStart->addWidget(butonStart, 0, Qt::AlignHCenter);
    layoutStart->addStretch(8);

    // Add the menu and gameplay pages
    pagini->addWidget(paginaStart);
    pagini->addWidget(paginaJoc);

    setCentralWidget(pagini);

    // Create the end-game screen
    auto* paginaFinal = new QLabel();

    paginaFinal->setPixmap(QPixmap(":/images/arena_meniu.png"));
    paginaFinal->setScaledContents(true);
    paginaFinal->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    auto* layoutFinal = new QVBoxLayout(paginaFinal);
    auto* mesajFinal = new QLabel();

    mesajFinal->setAlignment(Qt::AlignCenter);
    mesajFinal->setMinimumHeight(110);

    mesajFinal->setStyleSheet(
        "color: #FFE5A0;"
        "font-family: Georgia;"
        "font-size: 68px;"
        "font-weight: bold;"
        "background: qlineargradient("
        "x1:0, y1:0, x2:1, y2:0,"
        "stop:0 rgba(25, 15, 5, 0),"
        "stop:0.2 rgba(25, 15, 5, 160),"
        "stop:0.8 rgba(25, 15, 5, 160),"
        "stop:1 rgba(25, 15, 5, 0));"
    );

    // Add a shadow behind the title
    auto* umbraMesaj = new QGraphicsDropShadowEffect(mesajFinal);
    umbraMesaj->setBlurRadius(16);
    umbraMesaj->setOffset(4, 5);
    umbraMesaj->setColor(QColor(25, 15, 5, 230));

    mesajFinal->setGraphicsEffect(umbraMesaj);

    // Match summary details label
    auto* detaliiFinal = new QLabel();
    detaliiFinal->setAlignment(Qt::AlignCenter);
    detaliiFinal->setStyleSheet(
        "color: #FFF3D1;"
        "font-family: Georgia;"
        "font-size: 22px;"
        "font-weight: bold;"
        "background: rgba(25, 15, 5, 150);"
        "border: 1px solid rgba(245, 196, 90, 120);"
        "border-radius: 10px;"
        "padding: 10px 24px;"
    );

    auto* butonRestart = new QPushButton("JOACA DIN NOU");
    butonRestart->setFixedSize(360, 105);
    butonRestart->setCursor(Qt::PointingHandCursor);
    butonRestart->setStyleSheet(
        "QPushButton {"
        "border: none;"
        "border-image: url(:/images/buton_start_medieval.png);"
        "color: #FFE2A0;"
        "font-family: Georgia;"
        "font-size: 23px;"
        "font-weight: bold;"
        "}"
        "QPushButton:hover { color: white; }"
    );

    // Golden decorative elements
    auto* ornamentSus = new QLabel("────── ◆ ──────");
    auto* ornamentJos = new QLabel("────── ◆ ──────");

    ornamentSus->setAlignment(Qt::AlignCenter);
    ornamentJos->setAlignment(Qt::AlignCenter);

    ornamentSus->setStyleSheet(
        "color: #F5C45A; font-size: 22px; background: transparent;"
    );

    ornamentJos->setStyleSheet(
        "color: #F5C45A; font-size: 22px; background: transparent;"
    );

    layoutFinal->addStretch(3);
    layoutFinal->addWidget(ornamentSus);
    layoutFinal->addWidget(mesajFinal);
    layoutFinal->addWidget(ornamentJos);
    layoutFinal->addSpacing(12);
    layoutFinal->addWidget(detaliiFinal, 0, Qt::AlignHCenter);
    layoutFinal->addSpacing(24);
    layoutFinal->addWidget(butonRestart, 0, Qt::AlignHCenter);
    layoutFinal->addStretch(5);

    pagini->addWidget(paginaFinal);

    auto* computerTimer = new QTimer(this);

    // Restart the match
    connect(butonRestart, &QPushButton::clicked, this,
        [this, pagini, paginaJoc, computerTimer]()
        {
            game_.restart();

            ui.soldatButton->setChecked(true);
            ui.energyWidget->setEnergy(
                game_.getPlayerEnergy(),
                game_.getMaxEnergy()
            );

            ui.boardArea->update();
            pagini->setCurrentWidget(paginaJoc);
            energieAI_ = 6.0;
            computerTimer->start(1000);
        });

    ui.menuBar->hide();
    ui.mainToolBar->hide();
    ui.statusBar->hide();

    // Fade transition from menu to gameplay
    connect(butonStart, &QPushButton::clicked, this,
        [this, pagini, paginaStart, computerTimer]()
        {
            QPixmap captura = paginaStart->grab();

            pagini->setCurrentIndex(1);
            energieAI_ = 6.0;
            computerTimer->start(1000);

            auto* tranzitie = new QLabel(pagini);

            tranzitie->setPixmap(captura);
            tranzitie->setScaledContents(true);
            tranzitie->setGeometry(pagini->rect());
            tranzitie->show();
            tranzitie->raise();

            auto* efect = new QGraphicsOpacityEffect(tranzitie);

            tranzitie->setGraphicsEffect(efect);
            efect->setOpacity(1.0);

            auto* animatie = new QPropertyAnimation(
                efect, "opacity", tranzitie
            );

            animatie->setDuration(1500);
            animatie->setStartValue(1.0);
            animatie->setEndValue(0.0);

            connect(
                animatie,
                &QPropertyAnimation::finished,
                tranzitie,
                &QObject::deleteLater
            );

            animatie->start(QAbstractAnimation::DeleteWhenStopped);
        });

    // Update gameplay and energy
    auto* gameTimer = new QTimer(this);

    connect(gameTimer, &QTimer::timeout, this,
        [this, pagini, paginaFinal, mesajFinal, detaliiFinal, computerTimer]()
        {
            const double deltaTime = std::clamp(
                gameClock_.restart() / 1000.0,
                0.0,
                0.05
            );

            if (pagini->currentIndex() != 1)
                return;

            game_.update(deltaTime);

            // Check whether the match has ended
            if (game_.isGameOver())
            {
                computerTimer->stop();

                mesajFinal->setText(
                    QString::fromStdString(game_.getWinnerText())
                );

                detaliiFinal->setText(
                    QString("Durata: %1 s  |  Unitati plasate: %2  |  HP Castel: %3 - %4")
                    .arg(game_.getMatchDuration(), 0, 'f', 1)
                    .arg(game_.getPlayerUnitsSpawned())
                    .arg(game_.getBoard().getPlayerCastle().getCurrentHp())
                    .arg(game_.getBoard().getComputerCastle().getCurrentHp())
                );

                pagini->setCurrentWidget(paginaFinal);
                return;
            }

            ui.energyWidget->setEnergy(
                game_.getPlayerEnergy(),
                game_.getMaxEnergy()
            );

            // Enable or disable cards based on available energy
            ui.soldatButton->setEnabled(
                game_.canPlaceUnit(
                    UnitStats::getDefaultsFor(UnitType::Soldat).cost
                )
            );

            ui.tancButton->setEnabled(
                game_.canPlaceUnit(
                    UnitStats::getDefaultsFor(UnitType::Tanc).cost
                )
            );

            ui.arcasButton->setEnabled(
                game_.canPlaceUnit(
                    UnitStats::getDefaultsFor(UnitType::Arcas).cost
                )
            );

            ui.cercetasButton->setEnabled(
                game_.canPlaceUnit(
                    UnitStats::getDefaultsFor(UnitType::Cercetas).cost
                )
            );

            ui.magButton->setEnabled(
                game_.canPlaceUnit(
                    UnitStats::getDefaultsFor(UnitType::Mag).cost
                )
            );

            ui.boardArea->update();
        });

    gameClock_.start();
    gameTimer->start(16);

    // Spawn computer-controlled units
    connect(computerTimer, &QTimer::timeout, this,
        [this, pagini, bandaSus = true, tipUrmator = 0]() mutable
        {
            if (pagini->currentIndex() != 1 || game_.isGameOver())
                return;

            // The timer ticks once per second: the AI gains +1 energy,
            // exactly like the player (see Energy in Board.h), max 10
            energieAI_ = std::min(energieAI_ + 1.0, 10.0);

            // No unit limit: like the player, the AI is limited only by its energy

            const int rosiiSus = game_.countUnitsIf([](const Unit& u) {
                return u.getOwner() == PlayerSide::Player && u.getLane() == 0;
                });
            const int rosiiJos = game_.countUnitsIf([](const Unit& u) {
                return u.getOwner() == PlayerSide::Player && u.getLane() == 1;
                });
            const int albastriSus = game_.countUnitsIf([](const Unit& u) {
                return u.getOwner() == PlayerSide::Computer && u.getLane() == 0;
                });
            const int albastriJos = game_.countUnitsIf([](const Unit& u) {
                return u.getOwner() == PlayerSide::Computer && u.getLane() == 1;
                });

            Lane banda;
            if (rosiiJos > 0 && albastriJos == 0)
                banda = Lane::Bottom;
            else if (rosiiSus > 0 && albastriSus == 0)
                banda = Lane::Top;
            else if (albastriSus < albastriJos)
                banda = Lane::Top;
            else if (albastriJos < albastriSus)
                banda = Lane::Bottom;
            else
                banda = bandaSus ? Lane::Top : Lane::Bottom;

            // Default choice: rotate through all unit types
            const UnitType tipuri[] = {
                UnitType::Soldat,
                UnitType::Tanc,
                UnitType::Arcas,
                UnitType::Cercetas,
                UnitType::Mag
            };

            UnitType tip = tipuri[tipUrmator];

            // Find the player unit closest to the AI castle on the selected lane
            // (the most advanced one, so the biggest positionX)
            const Unit* celMaiAproape = nullptr;

            for (const auto& unit : game_.getUnits())
            {
                if (!unit || !unit->isAlive())
                    continue;

                if (unit->getOwner() != PlayerSide::Player ||
                    unit->getLane() != static_cast<int>(banda))
                    continue;

                if (celMaiAproape == nullptr ||
                    unit->getPositionX() > celMaiAproape->getPositionX())
                {
                    celMaiAproape = unit.get();
                }
            }

            // If there is an enemy on the lane, send the unit that beats it
            // (chosen from 1-vs-1 tests)
            if (celMaiAproape != nullptr)
            {
                switch (celMaiAproape->getType())
                {
                case UnitType::Soldat:   tip = UnitType::Mag;    break;
                case UnitType::Tanc:     tip = UnitType::Tanc;   break;
                case UnitType::Arcas:    tip = UnitType::Soldat; break;
                case UnitType::Cercetas: tip = UnitType::Soldat; break;
                case UnitType::Mag:      tip = UnitType::Tanc;   break;
                }
            }

            UnitStats stats = UnitStats::getDefaultsFor(tip);

            // Not enough energy: the AI waits and saves up
            // (just like the player would)
            if (energieAI_ < stats.cost)
                return;

            if (game_.spawnUnit(tip, PlayerSide::Computer, banda, stats))
            {
                energieAI_ -= stats.cost;
                tipUrmator = (tipUrmator + 1) % 5;
            }

            bandaSus = !bandaSus;
            ui.boardArea->update();
        });

    // Keyboard shortcuts for gameplay and testing

    // D - damage the blue castle
    auto* damageShortcut = new QShortcut(
        QKeySequence(Qt::Key_D), this
    );

    connect(damageShortcut, &QShortcut::activated, this,
        [this, pagini]()
        {
            if (pagini->currentIndex() != 1)
                return;

            game_.getBoard().getComputerCastle().takeDamage(100);
            ui.boardArea->update();
        });

    // A - damage the red castle
    auto* redDamageShortcut = new QShortcut(
        QKeySequence(Qt::Key_A), this
    );

    connect(redDamageShortcut, &QShortcut::activated, this,
        [this, pagini]()
        {
            if (pagini->currentIndex() != 1)
                return;

            game_.getBoard().getPlayerCastle().takeDamage(100);
            ui.boardArea->update();
        });

    // E - spawn on the top lane
    auto* topShortcut = new QShortcut(
        QKeySequence(Qt::Key_E), this
    );

    connect(topShortcut, &QShortcut::activated, this,
        [genereazaUnitate, pagini]()
        {
            if (pagini->currentIndex() == 1)
                genereazaUnitate(Lane::Top);
        });

    // J - spawn on the bottom lane
    auto* bottomShortcut = new QShortcut(
        QKeySequence(Qt::Key_J), this
    );

    connect(bottomShortcut, &QShortcut::activated, this,
        [genereazaUnitate, pagini]()
        {
            if (pagini->currentIndex() == 1)
                genereazaUnitate(Lane::Bottom);
        });

    // R - restart the game
    auto* resetShortcut = new QShortcut(
        QKeySequence(Qt::Key_R), this
    );

    connect(resetShortcut, &QShortcut::activated, this,
        [this, pagini, computerTimer]()
        {
            if (pagini->currentIndex() != 1)
                return;

            game_.restart();

            ui.energyWidget->setEnergy(
                game_.getPlayerEnergy(),
                game_.getMaxEnergy()
            );

            ui.boardArea->update();
            energieAI_ = 6.0;
            computerTimer->start(1000);
        });

    setWindowTitle("Castel Crush");
    resize(1100, 650);
}

GameWindow::~GameWindow()
{
}