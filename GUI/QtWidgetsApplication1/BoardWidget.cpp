#include "BoardWidget.h"
#include "../../Core/Board.h"
#include "../../Core/Game.h"
#include <QPainter>
#include <QPixmap>
#include <QColor>
#include <QTransform>
#include <QString>
#include <QRect>
#include <QSize>
#include <QDateTime>
#include <QMouseEvent>
#include <cmath>
#include <algorithm>

BoardWidget::BoardWidget(QWidget* parent)
    : QWidget(parent)
{}

void BoardWidget::setBoard(const Board* board)
{
    board_ = board;
    update();
}

void BoardWidget::setGame(const Game* game)
{
    game_ = game;
    update();
}

void BoardWidget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    // Arena background.
    // static = the image is loaded only once, on the first paint,
    // not on every frame (decoding a large PNG is very slow)
    static const QPixmap arena(":/images/arena.png");

    if (arena.isNull())
    {
        painter.fillRect(rect(), QColor("#7DAA5A"));
        painter.drawText(rect(), Qt::AlignCenter,
            "Imaginea arena.png nu a fost gasita!");
        return;
    }

    painter.drawPixmap(rect(), arena);

    // Castle images, also loaded only once.
    // Index in the array: 0 = normal, 1 = damaged, 2 = heavily damaged, 3 = destroyed
    static const QPixmap castelRosu[4] = {
        QPixmap(":/images/castel_rosu_normal.png"),
        QPixmap(":/images/castel_rosu_deteriorat.png"),
        QPixmap(":/images/castel_rosu_grav_deteriorat.png"),
        QPixmap(":/images/castel_rosu_distrus.png")
    };

    // The blue castle is mirrored so it faces left.
    // We mirror it only once, here.
    static const QTransform oglinda = QTransform().scale(-1, 1);

    static const QPixmap castelAlbastru[4] = {
        QPixmap(":/images/castel_albastru_normal.png").transformed(oglinda),
        QPixmap(":/images/castel_albastru_deteriorat.png").transformed(oglinda),
        QPixmap(":/images/castel_albastru_grav_deteriorat.png").transformed(oglinda),
        QPixmap(":/images/castel_albastru_distrus.png").transformed(oglinda)
    };

    // Pick the castle state based on its remaining HP
    auto stareCastel = [](const Castle& castel) -> int
        {
            if (castel.getCurrentHp() <= 0)
                return 3; // destroyed

            if (castel.getCurrentHp() <= castel.getMaxHp() / 2)
                return 2; // heavily damaged

            if (castel.getCurrentHp() <= castel.getMaxHp() * 3 / 4)
                return 1; // damaged

            return 0; // normal
        };

    int stareRosu = 0;
    int stareAlbastru = 0;

    if (board_ != nullptr)
    {
        stareRosu = stareCastel(board_->getPlayerCastle());
        stareAlbastru = stareCastel(board_->getComputerCastle());
    }

    const QPixmap& imagineRosie = castelRosu[stareRosu];
    const QPixmap& imagineAlbastra = castelAlbastru[stareAlbastru];

    int latimeCastel = width() / 5;
    int inaltimeCastel = height() / 2;

    QSize dimensiuneRosie = imagineRosie.size();
    dimensiuneRosie.scale(
        latimeCastel, inaltimeCastel, Qt::KeepAspectRatio
    );

    QSize dimensiuneAlbastra = imagineAlbastra.size();
    dimensiuneAlbastra.scale(
        latimeCastel, inaltimeCastel, Qt::KeepAspectRatio
    );

    int margine = -width() / 50;
    int liniaSus = height() * 45 / 100;
    int liniaJos = height() * 82 / 100;

    int xRosu = margine;
    int xAlbastru = width() - margine - dimensiuneAlbastra.width();

    // Draw one castle on each lane (top and bottom)
    for (int i = 0; i < 2; i++)
    {
        int linie = (i == 0) ? liniaSus : liniaJos;

        painter.drawPixmap(
            QRect(xRosu, linie - dimensiuneRosie.height(),
                dimensiuneRosie.width(), dimensiuneRosie.height()),
            imagineRosie
        );

        painter.drawPixmap(
            QRect(xAlbastru, linie - dimensiuneAlbastra.height(),
                dimensiuneAlbastra.width(), dimensiuneAlbastra.height()),
            imagineAlbastra
        );
    }

    deseneazaUnitati(
        painter,
        xRosu + dimensiuneRosie.width() - 20,
        xAlbastru + 20,
        liniaSus,
        liniaJos
    );

    deseneazaViata(painter);
}

// ---------- Helper functions for drawing units (visible only in this file) ----------

// Picks the sprite sheet for a unit, based on its type and team
static const QPixmap& alegeImagine(const Unit& unit)
{
    // Loaded only once (static), not on every frame
    static const QPixmap soldatRosu(":/images/Personaje/soldat.png");
    static const QPixmap soldatAlbastru(":/images/Personaje/soldat_albastru.png");

    static const QPixmap cavalerRosu(":/images/Personaje/cavaler.png");
    static const QPixmap cavalerAlbastru(":/images/Personaje/cavaler_albastru.png");

    static const QPixmap arcasRosu(":/images/Personaje/arcas.png");
    static const QPixmap arcasAlbastru(":/images/Personaje/arcas_albastru.png");

    static const QPixmap cercetasRosu(":/images/Personaje/cercetas.png");
    static const QPixmap cercetasAlbastru(":/images/Personaje/cercetas_albastru.png");

    static const QPixmap magRosu(":/images/Personaje/mag.png");
    static const QPixmap magAlbastru(":/images/Personaje/mag_albastru.png");

    bool esteRosu = unit.getOwner() == PlayerSide::Player;

    switch (unit.getType())
    {
    case UnitType::Tanc:
        return esteRosu ? cavalerRosu : cavalerAlbastru;

    case UnitType::Arcas:
        return esteRosu ? arcasRosu : arcasAlbastru;

    case UnitType::Cercetas:
        return esteRosu ? cercetasRosu : cercetasAlbastru;

    case UnitType::Mag:
        return esteRosu ? magRosu : magAlbastru;

    default: // Soldat
        return esteRosu ? soldatRosu : soldatAlbastru;
    }
}

// Size (in pixels) at which each unit is drawn on screen
static QSize dimensiuneSprite(const Unit& unit)
{
    bool esteRosu = unit.getOwner() == PlayerSide::Player;

    switch (unit.getType())
    {
    case UnitType::Soldat:
        return esteRosu ? QSize(64, 88) : QSize(70, 96);

    case UnitType::Tanc:
        return QSize(80, 108);

    case UnitType::Arcas:
        return QSize(60, 85);

    case UnitType::Cercetas:
        return QSize(58, 83);

    case UnitType::Mag:
        return QSize(65, 95);
    }

    return QSize(70, 96);
}

// True if the unit is attacking right now
// (an enemy in front of it, or the enemy castle, is within its range)
static bool esteInAtac(const Unit& unit, const Game& game)
{
    bool esteRosu = unit.getOwner() == PlayerSide::Player;

    for (const auto& adversar : game.getUnits())
    {
        if (!adversar || !adversar->isAlive())
            continue;

        if (adversar->getOwner() == unit.getOwner() ||
            adversar->getLane() != unit.getLane())
            continue;

        double diferenta = adversar->getPositionX() - unit.getPositionX();

        // Distance measured in the direction the unit walks
        // (red walks to the right, blue walks to the left)
        double distantaInFata = esteRosu ? diferenta : -diferenta;

        if (distantaInFata >= 0 && distantaInFata <= unit.getRange())
            return true;
    }

    double xCastelInamic = esteRosu
        ? game.getBoard().getComputerSpawnX()
        : game.getBoard().getPlayerSpawnX();

    return std::abs(xCastelInamic - unit.getPositionX()) <= unit.getRange();
}

// Draws a small HP bar above a unit, at (x, y)
static void deseneazaBaraHp(QPainter& painter, const Unit& unit, int x, int y)
{
    int maxHp = unit.getMaxHp();

    // The bar is shown only when the unit is damaged
    if (maxHp <= 0 || unit.getHp() >= maxHp)
        return;

    int baraLatime = 36;
    int baraInaltime = 4;
    int baraX = x - baraLatime / 2;

    double procentHp = std::clamp(
        static_cast<double>(unit.getHp()) / maxHp,
        0.0,
        1.0
    );

    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, true);

    // Dark background of the bar
    painter.setPen(QPen(QColor(15, 15, 15, 220), 1));
    painter.setBrush(QColor(25, 25, 25, 190));
    painter.drawRoundedRect(
        QRectF(baraX, y, baraLatime, baraInaltime),
        2.0, 2.0
    );

    // Colored part, proportional to the remaining HP
    QColor culoareHp = (unit.getOwner() == PlayerSide::Player)
        ? QColor(225, 65, 65)
        : QColor(65, 150, 245);

    painter.setPen(Qt::NoPen);
    painter.setBrush(culoareHp);
    painter.drawRoundedRect(
        QRectF(baraX, y, baraLatime * procentHp, baraInaltime),
        2.0, 2.0
    );

    painter.restore();
}

// ---------- Drawing all units ----------

void BoardWidget::deseneazaUnitati(
    QPainter& painter, int inceput, int sfarsit,
    int liniaSus, int liniaJos) const
{
    if (game_ == nullptr)
        return;

    double lungimeBanda = game_->getBoard().getLaneLength();

    if (lungimeBanda <= 0)
        return;

    for (const auto& unit : game_->getUnits())
    {
        if (!unit || !unit->isAlive())
            continue;

        // Position on screen: lane progress (0..1) mapped between the two castles
        double progres = unit->getPositionX() / lungimeBanda;

        int x = inceput +
            static_cast<int>((sfarsit - inceput) * progres);

        int y = (unit->getLane() == 0)
            ? liniaSus - 12
            : liniaJos - 12;

        bool esteRosu = unit->getOwner() == PlayerSide::Player;

        const QPixmap& imagine = alegeImagine(*unit);

        // Missing image: draw a colored circle instead
        if (imagine.isNull())
        {
            painter.setPen(Qt::black);
            painter.setBrush(esteRosu
                ? QColor(190, 30, 30)
                : QColor(30, 90, 210));

            painter.drawEllipse(QPoint(x, y), 12, 12);
            continue;
        }

        // Each sprite sheet has 4 columns and 2 rows
        // (row 0 = walking, row 1 = attacking)
        int latimeCadru = imagine.width() / 4;
        int inaltimeCadru = imagine.height() / 2;

        double distantaParcursa = esteRosu
            ? unit->getPositionX()
            : lungimeBanda - unit->getPositionX();

        bool ajunsLaCastel = esteRosu
            ? unit->getPositionX() >= lungimeBanda
            : unit->getPositionX() <= 0.0;

        // Walking: the frame changes with the distance travelled
        int cadru = ajunsLaCastel
            ? 0
            : static_cast<int>(distantaParcursa / 9.0) % 4;

        int rand = 0;

        // Attacking: second row, the frame changes with time
        if (esteInAtac(*unit, *game_))
        {
            rand = 1;
            cadru = static_cast<int>(
                (QDateTime::currentMSecsSinceEpoch() / 160) % 4
                );
        }

        QRect sursa(
            cadru * latimeCadru,
            rand * inaltimeCadru,
            latimeCadru,
            inaltimeCadru
        );

        QSize dimensiune = dimensiuneSprite(*unit);

        QRect destinatie(
            x - dimensiune.width() / 2,
            y + 12 - dimensiune.height(),
            dimensiune.width(),
            dimensiune.height()
        );

        painter.drawPixmap(destinatie, imagine, sursa);

        deseneazaBaraHp(painter, *unit, x, destinatie.top() - 4);
    }
}

void BoardWidget::deseneazaViata(QPainter& painter) const
{
    if (board_ == nullptr)
        return;

    const Castle& rosu = board_->getPlayerCastle();
    const Castle& albastru = board_->getComputerCastle();

    auto deseneazaBara = [&painter](
        const Castle& castel, const QString& nume, int x)
        {
            int hp = castel.getCurrentHp();
            int maxHp = castel.getMaxHp();

            if (maxHp <= 0)
                return;

            painter.fillRect(
                QRect(x, 10, 185, 30),
                QColor(0, 0, 0, 160)
            );

            painter.setPen(Qt::white);
            painter.drawText(
                QRect(x, 10, 185, 30),
                Qt::AlignCenter,
                QString("%1: %2/%3 HP")
                .arg(nume).arg(hp).arg(maxHp)
            );

            QColor culoare(80, 190, 90);

            if (hp <= maxHp / 2)
                culoare = QColor(220, 60, 60);
            else if (hp <= maxHp * 3 / 4)
                culoare = QColor(240, 190, 60);

            painter.fillRect(
                x, 45, 185, 10,
                QColor(40, 40, 40)
            );

            painter.fillRect(
                x, 45, 185 * hp / maxHp, 10, culoare
            );
        };

    deseneazaBara(rosu, "Rosu", 20);
    deseneazaBara(albastru, "Albastru", width() - 205);

    QString mesaj;

    if (rosu.getCurrentHp() <= 0 &&
        albastru.getCurrentHp() <= 0)
    {
        mesaj = "Remiza!";
    }
    else if (rosu.getCurrentHp() <= 0)
    {
        mesaj = "Albastru a castigat!";
    }
    else if (albastru.getCurrentHp() <= 0)
    {
        mesaj = "Rosu a castigat!";
    }

    if (!mesaj.isEmpty())
    {
        QRect zonaMesaj(width() / 2 - 160, 15, 320, 40);

        painter.fillRect(zonaMesaj, QColor(0, 0, 0, 180));
        painter.setPen(Qt::white);
        painter.drawText(zonaMesaj, Qt::AlignCenter, mesaj);
    }
}


void BoardWidget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton &&
        game_ != nullptr && !game_->isGameOver())
    {
        if (event->pos().y() > height() - 140)
        {
            QWidget::mousePressEvent(event);
            return;
        }

        const Lane selectedLane =
            (event->pos().y() < height() / 2)
            ? Lane::Top
            : Lane::Bottom;

        if (onLaneClicked_)
            onLaneClicked_(selectedLane);
    }

    QWidget::mousePressEvent(event);
}