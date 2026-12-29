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

    pregatesteArena();      // unit cards over the arena, board linked to the game
    creeazaPagini();        // menu, game and end-of-match pages
    creeazaTimere();        // game loop and computer AI
    conecteazaButoane();    // "INCEPE JOCUL" and "JOACA DIN NOU"
    adaugaScurtaturi();     // keyboard shortcuts

    setWindowTitle("Castel Crush");
    resize(1100, 650);
}

GameWindow::~GameWindow()
{}

// =====================================================================
// Setup
// =====================================================================

// Turns a button into a unit card (picture, size, selection frame)
static void pregatesteCartonas(QPushButton* buton, const QString& imagine)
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
}

void GameWindow::pregatesteArena()
{
    // Move the unit panel over the arena
    ui.verticalLayout->removeWidget(ui.unitPanel);
    ui.unitPanel->setParent(ui.boardArea);

    ui.unitPanel->setStyleSheet(
        "QWidget#unitPanel { background: transparent; }"
    );

    ui.unitLayout->setContentsMargins(0, 0, 0, 0);
    ui.unitLayout->setSpacing(0);

    // Configure unit cards
    pregatesteCartonas(ui.soldatButton, ":/images/Cartonase/soldat.png");
    pregatesteCartonas(ui.tancButton, ":/images/Cartonase/cavaler.png");
    pregatesteCartonas(ui.arcasButton, ":/images/Cartonase/arcas.png");
    pregatesteCartonas(ui.cercetasButton, ":/images/Cartonase/cercetas.png");
    pregatesteCartonas(ui.magButton, ":/images/Cartonase/mag.png");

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

    // Spawn units when a lane is clicked
    ui.boardArea->setOnLaneClicked([this](Lane banda)
        {
            plaseazaUnitateJucator(banda);
        });

    ui.energyWidget->setEnergy(
        game_.getPlayerEnergy(),
        game_.getMaxEnergy()
    );
}

void GameWindow::creeazaPagini()
{
    // The game page is the window's original central widget
    paginaJoc_ = takeCentralWidget();
    pagini_ = new QStackedWidget(this);

    creeazaPaginaStart();

    // Add the menu and gameplay pages
    pagini_->addWidget(paginaStart_);
    pagini_->addWidget(paginaJoc_);

    setCentralWidget(pagini_);

    creeazaPaginaFinal();
    pagini_->addWidget(paginaFinal_);

    ui.menuBar->hide();
    ui.mainToolBar->hide();
    ui.statusBar->hide();
}

void GameWindow::creeazaPaginaStart()
{
    // Main menu
    paginaStart_ = new QLabel();

    paginaStart_->setPixmap(QPixmap(":/images/arena_meniu.png"));
    paginaStart_->setScaledContents(true);
    paginaStart_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    auto* layoutStart = new QVBoxLayout(paginaStart_);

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
    butonStart_ = new QPushButton("INCEPE JOCUL");

    butonStart_->setFixedSize(360, 105);
    butonStart_->setCursor(Qt::PointingHandCursor);

    butonStart_->setStyleSheet(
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
    layoutStart->addWidget(butonStart_, 0, Qt::AlignHCenter);
    layoutStart->addStretch(8);
}

void GameWindow::creeazaPaginaFinal()
{
    // Create the end-game screen
    paginaFinal_ = new QLabel();

    paginaFinal_->setPixmap(QPixmap(":/images/arena_meniu.png"));
    paginaFinal_->setScaledContents(true);
    paginaFinal_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    auto* layoutFinal = new QVBoxLayout(paginaFinal_);
    mesajFinal_ = new QLabel();

    mesajFinal_->setAlignment(Qt::AlignCenter);
    mesajFinal_->setMinimumHeight(110);

    mesajFinal_->setStyleSheet(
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
    auto* umbraMesaj = new QGraphicsDropShadowEffect(mesajFinal_);
    umbraMesaj->setBlurRadius(16);
    umbraMesaj->setOffset(4, 5);
    umbraMesaj->setColor(QColor(25, 15, 5, 230));

    mesajFinal_->setGraphicsEffect(umbraMesaj);

    // Match summary details label
    detaliiFinal_ = new QLabel();
    detaliiFinal_->setAlignment(Qt::AlignCenter);
    detaliiFinal_->setStyleSheet(
        "color: #FFF3D1;"
        "font-family: Georgia;"
        "font-size: 22px;"
        "font-weight: bold;"
        "background: rgba(25, 15, 5, 150);"
        "border: 1px solid rgba(245, 196, 90, 120);"
        "border-radius: 10px;"
        "padding: 10px 24px;"
    );

    butonRestart_ = new QPushButton("JOACA DIN NOU");
    butonRestart_->setFixedSize(360, 105);
    butonRestart_->setCursor(Qt::PointingHandCursor);
    butonRestart_->setStyleSheet(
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
    layoutFinal->addWidget(mesajFinal_);
    layoutFinal->addWidget(ornamentJos);
    layoutFinal->addSpacing(12);
    layoutFinal->addWidget(detaliiFinal_, 0, Qt::AlignHCenter);
    layoutFinal->addSpacing(24);
    layoutFinal->addWidget(butonRestart_, 0, Qt::AlignHCenter);
    layoutFinal->addStretch(5);
}

void GameWindow::creeazaTimere()
{
    // Computer AI: one decision per second (started when a match starts)
    computerTimer_ = new QTimer(this);
    connect(computerTimer_, &QTimer::timeout, this, &GameWindow::spawnComputerUnit);

    // Game loop: update gameplay and energy about 60 times per second
    gameTimer_ = new QTimer(this);
    connect(gameTimer_, &QTimer::timeout, this, &GameWindow::actualizeazaJoc);

    gameClock_.start();
    gameTimer_->start(16);
}

void GameWindow::conecteazaButoane()
{
    connect(butonStart_, &QPushButton::clicked, this, &GameWindow::apasaStart);
    connect(butonRestart_, &QPushButton::clicked, this, &GameWindow::apasaRestart);
}

void GameWindow::adaugaScurtaturi()
{
    // Keyboard shortcuts for gameplay and testing

    // D - damage the blue castle
    auto* damageShortcut = new QShortcut(QKeySequence(Qt::Key_D), this);

    connect(damageShortcut, &QShortcut::activated, this, [this]()
        {
            if (pagini_->currentIndex() != 1)
                return;

            game_.getBoard().getComputerCastle().takeDamage(100);
            ui.boardArea->update();
        });

    // A - damage the red castle
    auto* redDamageShortcut = new QShortcut(QKeySequence(Qt::Key_A), this);

    connect(redDamageShortcut, &QShortcut::activated, this, [this]()
        {
            if (pagini_->currentIndex() != 1)
                return;

            game_.getBoard().getPlayerCastle().takeDamage(100);
            ui.boardArea->update();
        });

    // E - spawn on the top lane
    auto* topShortcut = new QShortcut(QKeySequence(Qt::Key_E), this);

    connect(topShortcut, &QShortcut::activated, this, [this]()
        {
            if (pagini_->currentIndex() == 1)
                plaseazaUnitateJucator(Lane::Top);
        });

    // J - spawn on the bottom lane
    auto* bottomShortcut = new QShortcut(QKeySequence(Qt::Key_J), this);

    connect(bottomShortcut, &QShortcut::activated, this, [this]()
        {
            if (pagini_->currentIndex() == 1)
                plaseazaUnitateJucator(Lane::Bottom);
        });

    // R - restart the game
    auto* resetShortcut = new QShortcut(QKeySequence(Qt::Key_R), this);

    connect(resetShortcut, &QShortcut::activated, this, [this]()
        {
            if (pagini_->currentIndex() == 1)
                reseteazaMeci();
        });
}

// =====================================================================
// Player actions
// =====================================================================

// Spawn the selected unit type on the given lane
void GameWindow::plaseazaUnitateJucator(Lane banda)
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
}

// "INCEPE JOCUL": show the game page with a fade transition from the menu
void GameWindow::apasaStart()
{
    QPixmap captura = paginaStart_->grab();

    pagini_->setCurrentIndex(1);
    energieAI_ = 6.0;
    computerTimer_->start(1000);

    // A picture of the menu is placed over the game and slowly faded out
    auto* tranzitie = new QLabel(pagini_);

    tranzitie->setPixmap(captura);
    tranzitie->setScaledContents(true);
    tranzitie->setGeometry(pagini_->rect());
    tranzitie->show();
    tranzitie->raise();

    auto* efect = new QGraphicsOpacityEffect(tranzitie);

    tranzitie->setGraphicsEffect(efect);
    efect->setOpacity(1.0);

    auto* animatie = new QPropertyAnimation(efect, "opacity", tranzitie);

    animatie->setDuration(1500);
    animatie->setStartValue(1.0);
    animatie->setEndValue(0.0);

    connect(animatie, &QPropertyAnimation::finished, tranzitie, &QObject::deleteLater);

    animatie->start(QAbstractAnimation::DeleteWhenStopped);
}

// "JOACA DIN NOU": new match, back on the game page
void GameWindow::apasaRestart()
{
    ui.soldatButton->setChecked(true);
    pagini_->setCurrentWidget(paginaJoc_);

    reseteazaMeci();
}

// Used by "JOACA DIN NOU" and by the R key
void GameWindow::reseteazaMeci()
{
    game_.restart();

    ui.energyWidget->setEnergy(
        game_.getPlayerEnergy(),
        game_.getMaxEnergy()
    );

    ui.boardArea->update();

    energieAI_ = 6.0;
    computerTimer_->start(1000);
}

// =====================================================================
// Game loop
// =====================================================================

void GameWindow::actualizeazaJoc()
{
    // Real time since the previous tick, at most 0.05 s
    const double deltaTime = std::clamp(
        gameClock_.restart() / 1000.0,
        0.0,
        0.05
    );

    if (pagini_->currentIndex() != 1)
        return;

    game_.update(deltaTime);

    // Check whether the match has ended
    if (game_.isGameOver())
    {
        arataEcranFinal();
        return;
    }

    ui.energyWidget->setEnergy(
        game_.getPlayerEnergy(),
        game_.getMaxEnergy()
    );

    actualizeazaCartonase();

    ui.boardArea->update();
}

// Enable or disable cards based on available energy
void GameWindow::actualizeazaCartonase()
{
    auto poatePlasa = [this](UnitType tip)
        {
            return game_.canPlaceUnit(UnitStats::getDefaultsFor(tip).cost);
        };

    ui.soldatButton->setEnabled(poatePlasa(UnitType::Soldat));
    ui.tancButton->setEnabled(poatePlasa(UnitType::Tanc));
    ui.arcasButton->setEnabled(poatePlasa(UnitType::Arcas));
    ui.cercetasButton->setEnabled(poatePlasa(UnitType::Cercetas));
    ui.magButton->setEnabled(poatePlasa(UnitType::Mag));
}

void GameWindow::arataEcranFinal()
{
    computerTimer_->stop();

    mesajFinal_->setText(
        QString::fromStdString(game_.getWinnerText())
    );

    detaliiFinal_->setText(
        QString("Durata: %1 s  |  Unitati plasate: %2  |  HP Castel: %3 - %4")
        .arg(game_.getMatchDuration(), 0, 'f', 1)
        .arg(game_.getPlayerUnitsSpawned())
        .arg(game_.getBoard().getPlayerCastle().getCurrentHp())
        .arg(game_.getBoard().getComputerCastle().getCurrentHp())
    );

    pagini_->setCurrentWidget(paginaFinal_);
}

// =====================================================================
// Computer AI
// =====================================================================

// Called once per second by computerTimer_
void GameWindow::spawnComputerUnit()
{
    if (pagini_->currentIndex() != 1 || game_.isGameOver())
        return;

    // The timer ticks once per second: the AI gains +1 energy,
    // exactly like the player (see Energy in Board.h), max 10
    energieAI_ = std::min(energieAI_ + 1.0, 10.0);

    // No unit limit: like the player, the AI is limited only by its energy

    Lane banda = alegeBandaAI();
    UnitType tip = alegeUnitateAI(banda);
    UnitStats stats = UnitStats::getDefaultsFor(tip);

    // Not enough energy: the AI waits and saves up
    // (just like the player would)
    if (energieAI_ < stats.cost)
        return;

    if (game_.spawnUnit(tip, PlayerSide::Computer, banda, stats))
    {
        energieAI_ -= stats.cost;
        tipUrmatorAI_ = (tipUrmatorAI_ + 1) % 5;
    }

    bandaSusAI_ = !bandaSusAI_;
    ui.boardArea->update();
}

// Defend a lane where the player attacks alone, otherwise balance the two lanes
Lane GameWindow::alegeBandaAI() const
{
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

    if (rosiiJos > 0 && albastriJos == 0)
        return Lane::Bottom;
    if (rosiiSus > 0 && albastriSus == 0)
        return Lane::Top;
    if (albastriSus < albastriJos)
        return Lane::Top;
    if (albastriJos < albastriSus)
        return Lane::Bottom;

    return bandaSusAI_ ? Lane::Top : Lane::Bottom;
}

// Send the unit that beats the most advanced player unit on the lane
UnitType GameWindow::alegeUnitateAI(Lane banda) const
{
    // Default choice: rotate through all unit types
    const UnitType tipuri[] = {
        UnitType::Soldat,
        UnitType::Tanc,
        UnitType::Arcas,
        UnitType::Cercetas,
        UnitType::Mag
    };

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

    // Empty lane: use the rotation
    if (celMaiAproape == nullptr)
        return tipuri[tipUrmatorAI_];

    // Otherwise send the counter unit (chosen from 1-vs-1 tests)
    switch (celMaiAproape->getType())
    {
    case UnitType::Soldat:   return UnitType::Mag;
    case UnitType::Tanc:     return UnitType::Tanc;
    case UnitType::Arcas:    return UnitType::Soldat;
    case UnitType::Cercetas: return UnitType::Soldat;
    case UnitType::Mag:      return UnitType::Tanc;
    }

    return tipuri[tipUrmatorAI_];
}