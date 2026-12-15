#include "EnergyWidget.h"

#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <QFont>

#include <algorithm>
#include <cmath>

EnergyWidget::EnergyWidget(QWidget* parent)
    : QWidget(parent)
{
    setMinimumHeight(54);
}

void EnergyWidget::setEnergy(double current, double max)
{
    const double safeMax = std::max(1.0, max);
    const double safeCurrent = std::clamp(current, 0.0, safeMax);

    if (currentEnergy_ != safeCurrent || maxEnergy_ != safeMax)
    {
        currentEnergy_ = safeCurrent;
        maxEnergy_ = safeMax;
        update();
    }
}

QSize EnergyWidget::sizeHint() const
{
    return QSize(650, 58);
}

QSize EnergyWidget::minimumSizeHint() const
{
    return QSize(320, 48);
}

void EnergyWidget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // Background of the lower interface
    painter.fillRect(rect(), QColor(20, 17, 26));

    // Centered medieval panel
    const double panelWidth = std::min(
        static_cast<double>(width() - 16), 650.0
    );

    if (panelWidth <= 0)
        return;

    QRectF panel(
        (width() - panelWidth) / 2.0,
        4,
        panelWidth,
        height() - 8
    );

    QLinearGradient background(
        panel.topLeft(),
        panel.bottomLeft()
    );

    background.setColorAt(0.0, QColor(58, 42, 64));
    background.setColorAt(1.0, QColor(29, 22, 38));

    painter.setBrush(background);
    painter.setPen(QPen(QColor(191, 145, 75), 2));
    painter.drawRoundedRect(panel, 12, 12);

    // Energy label
    QRectF textArea(
        panel.left() + 10,
        panel.top() + 4,
        125,
        panel.height() - 8
    );

    QFont font("Georgia", 10, QFont::Bold);
    painter.setFont(font);
    painter.setPen(QColor(255, 225, 160));

    QString energyText = QString("ENERGIE\n%1 / %2")
        .arg(currentEnergy_, 0, 'f', 1)
        .arg(maxEnergy_, 0, 'f', 0);

    painter.drawText(
        textArea,
        Qt::AlignCenter,
        energyText
    );

    // Area occupied by the crystals
    QRectF crystalArea(
        panel.left() + 145,
        panel.top() + 10,
        panel.width() - 160,
        panel.height() - 20
    );

    const int segments = std::clamp(
        static_cast<int>(std::round(maxEnergy_)),
        1,
        20
    );

    const double gap = 5.0;

    const double segmentWidth =
        (crystalArea.width() - gap * (segments - 1))
        / segments;

    if (segmentWidth <= 2.0)
        return;

    for (int i = 0; i < segments; ++i)
    {
        QRectF crystal(
            crystalArea.left() + i * (segmentWidth + gap),
            crystalArea.top(),
            segmentWidth,
            crystalArea.height()
        );

        // Empty crystal
        painter.setBrush(QColor(35, 29, 47));
        painter.setPen(QPen(QColor(103, 78, 118), 1));

        painter.drawRoundedRect(crystal, 5, 5);

        // Fill level of the crystal
        const double fill = std::clamp(
            currentEnergy_ - i,
            0.0,
            1.0
        );

        if (fill <= 0.0)
            continue;

        QRectF inner = crystal.adjusted(2, 2, -2, -2);

        QPainterPath shape;
        shape.addRoundedRect(inner, 4, 4);

        QLinearGradient glow(
            inner.topLeft(),
            inner.bottomLeft()
        );

        glow.setColorAt(0.0, QColor(225, 145, 255));
        glow.setColorAt(0.5, QColor(162, 68, 220));
        glow.setColorAt(1.0, QColor(100, 38, 158));

        painter.save();
        painter.setClipPath(shape);

        QRectF filledArea = inner;
        filledArea.setWidth(inner.width() * fill);

        painter.fillRect(filledArea, glow);

        painter.restore();
    }
}