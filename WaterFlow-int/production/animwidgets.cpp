#include "animwidgets.h"
#include "lot.h"

#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QTimer>
#include <QVBoxLayout>
#include <QVariantAnimation>
#include <cmath>

namespace {
constexpr int kFrameMs = 33; // ~30 images/s
constexpr double kTwoPi = 6.283185307179586;
}

// ===========================================================================
//  TankWidget
// ===========================================================================
TankWidget::TankWidget(const QString &product, QWidget *parent)
    : QWidget(parent), m_name(product) {
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    m_timer = new QTimer(this);
    m_timer->setInterval(kFrameMs);
    connect(m_timer, &QTimer::timeout, this, [this] {
        m_phase = std::fmod(m_phase + 0.14, kTwoPi);
        update();
    });

    m_anim = new QVariantAnimation(this);
    m_anim->setDuration(1100);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_anim, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) {
        m_level = v.toDouble();
        update();
    });
}

void TankWidget::setLevel(int percent) {
    setToolTip(QString("%1 : %2 % de la capacité maximale").arg(m_name).arg(percent));
    if (percent == m_target)
        return;
    m_target = percent;
    m_anim->stop();
    m_anim->setStartValue(m_level);
    m_anim->setEndValue(double(percent));
    m_anim->start();
}

void TankWidget::showEvent(QShowEvent *) { m_timer->start(); }
void TankWidget::hideEvent(QHideEvent *) { m_timer->stop(); }

void TankWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const int labelH = 30;
    const double tw = qMin(width() - 8.0, 76.0);
    const QRectF tank((width() - tw) / 2, 4, tw, height() - labelH - 8);

    QPainterPath shape;
    shape.addRoundedRect(tank, 12, 12);
    p.fillPath(shape, QColor("#eef5fa"));

    const QColor color = m_target < 20 ? QColor("#e74c3c")
                       : m_target < 50 ? QColor("#f39c12")
                                       : QColor("#00aeda");

    const double fill = qBound(0.0, m_level, 100.0) / 100.0;
    if (fill > 0) {
        p.save();
        p.setClipPath(shape);
        const double surface = tank.bottom() - tank.height() * fill;
        // deux vagues décalées pour donner de la profondeur
        for (int layer = 0; layer < 2; ++layer) {
            QPainterPath wave;
            wave.moveTo(tank.left(), tank.bottom());
            for (double x = 0; x <= tank.width() + 2; x += 2) {
                const double angle = x / tank.width() * kTwoPi * 1.2
                                     + (layer ? -m_phase + 2.0 : m_phase);
                wave.lineTo(tank.left() + x, surface + std::sin(angle) * (layer ? 2.2 : 3.0));
            }
            wave.lineTo(tank.right(), tank.bottom());
            wave.closeSubpath();
            QColor c = color;
            c.setAlpha(layer ? 215 : 110);
            p.fillPath(wave, c);
        }
        p.restore();
    }

    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(QColor("#b9d3e4"), 1.5));
    p.drawPath(shape);

    // pourcentage sur une pastille, lisible quel que soit le niveau
    QFont f = font();
    f.setBold(true);
    f.setPointSizeF(font().pointSizeF() + 1);
    p.setFont(f);
    const QString text = QString::number(qRound(m_level)) + " %";
    const double pw = QFontMetricsF(f).horizontalAdvance(text) + 12;
    const QRectF pill(tank.center().x() - pw / 2, tank.center().y() - 10, pw, 20);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(255, 255, 255, 225));
    p.drawRoundedRect(pill, 10, 10);
    p.setPen(QColor("#0b3d73"));
    p.drawText(pill, Qt::AlignCenter, text);

    // nom du produit sur deux lignes : "Eau plate" / "0,5 L"
    f.setBold(false);
    f.setPointSizeF(qMax(7.0, font().pointSizeF() - 1));
    p.setFont(f);
    QString label = m_name;
    const int unit = label.lastIndexOf(' ');
    const int cut = unit > 0 ? label.lastIndexOf(' ', unit - 1) : -1;
    if (cut > 0)
        label[cut] = '\n';
    p.drawText(QRectF(0, height() - labelH, width(), labelH), Qt::AlignCenter, label);
}

// ===========================================================================
//  ConveyorWidget
// ===========================================================================
ConveyorWidget::ConveyorWidget(QWidget *parent) : QWidget(parent) {
    setFixedHeight(80);
    m_timer = new QTimer(this);
    m_timer->setInterval(kFrameMs);
    connect(m_timer, &QTimer::timeout, this, [this] {
        m_offset += 1.6;
        update();
    });
}

void ConveyorWidget::setState(bool running, const QString &title, const QString &detail) {
    m_running = running;
    m_title = title;
    m_detail = detail;
    updateTimer();
    update();
}

void ConveyorWidget::updateTimer() {
    if (m_running && isVisible())
        m_timer->start();
    else
        m_timer->stop();
}

void ConveyorWidget::showEvent(QShowEvent *) { updateTimer(); }
void ConveyorWidget::hideEvent(QHideEvent *) { m_timer->stop(); }

void ConveyorWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QLinearGradient bg(0, 0, width(), 0);
    bg.setColorAt(0, QColor("#0a3f78"));
    bg.setColorAt(1, QColor("#0f6aa8"));
    p.setPen(Qt::NoPen);
    p.setBrush(bg);
    p.drawRoundedRect(rect(), 10, 10);

    // --- texte d'état à gauche
    const int infoW = 230;
    p.setBrush(m_running ? QColor("#2ecc71") : QColor("#a9bdd0"));
    p.drawEllipse(QRectF(16, 22, 9, 9));
    QFont f = font();
    f.setBold(true);
    f.setPointSizeF(font().pointSizeF() + 2);
    p.setFont(f);
    p.setPen(Qt::white);
    p.drawText(QRectF(32, 16, infoW - 36, 22), Qt::AlignVCenter,
               QFontMetrics(f).elidedText(m_title, Qt::ElideRight, infoW - 36));
    p.setFont(font());
    p.setPen(QColor("#bfe3f5"));
    p.drawText(QRectF(16, 44, infoW - 20, 34), Qt::TextWordWrap, m_detail);

    // --- tapis
    const QRectF belt(infoW, height() - 20, width() - infoW - 14, 10);
    if (belt.width() < 120)
        return;
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#06284d"));
    p.drawRoundedRect(belt, 5, 5);
    p.setClipRect(QRectF(belt.left(), 0, belt.width(), height()));

    p.setPen(QPen(QColor("#5f86ad"), 2));
    for (double x = belt.left() + std::fmod(m_offset, 16.0); x < belt.right(); x += 16)
        p.drawLine(QPointF(x, belt.top() + 3), QPointF(x - 4, belt.bottom() - 3));

    const double nozzle = belt.left() + belt.width() * 0.5; // poste de remplissage
    const double fillZone = 46;                             // distance de remplissage
    const double spacing = 62;
    const double bw = 22, bh = 42;
    bool pouring = false;

    for (double x = belt.left() - spacing + std::fmod(m_offset, spacing);
         x < belt.right() + spacing; x += spacing) {
        // 0 avant le poste, 1 une fois le remplissage terminé
        const double fill = qBound(0.0, (x - (nozzle - fillZone / 2)) / fillZone, 1.0);
        if (fill > 0 && fill < 1)
            pouring = true;

        const double top = belt.top() - bh;
        QPainterPath bottle;
        bottle.addRoundedRect(QRectF(x - bw / 2, top + 11, bw, bh - 11), 6, 6);
        QPainterPath neck;
        neck.addRect(QRectF(x - 5, top + 3, 10, 12));
        bottle = bottle.united(neck);

        p.save();
        p.setClipPath(bottle, Qt::IntersectClip);
        p.fillRect(QRectF(x - bw / 2, top, bw, bh), QColor(255, 255, 255, 45));
        const double water = (bh - 12) * fill;
        p.fillRect(QRectF(x - bw / 2, belt.top() - water, bw, water), QColor("#35c8ee"));
        p.restore();

        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(QColor("#d8f2fc"), 1.4));
        p.drawPath(bottle);
        if (fill >= 1) { // bouchon
            p.setPen(Qt::NoPen);
            p.setBrush(Qt::white);
            p.drawRoundedRect(QRectF(x - 7, top - 1, 14, 6), 2, 2);
        }
    }

    // buse + filet d'eau
    p.setPen(Qt::NoPen);
    if (m_running && pouring) {
        p.setBrush(QColor("#7fe0fa"));
        p.drawRect(QRectF(nozzle - 2, 16, 4, belt.top() - bh - 13));
    }
    p.setBrush(QColor("#d3e4f0"));
    p.drawRoundedRect(QRectF(nozzle - 17, 4, 34, 9), 3, 3);
    p.drawRect(QRectF(nozzle - 5, 13, 10, 5));
}

// ===========================================================================
//  KpiCard
// ===========================================================================
KpiCard::KpiCard(const QString &caption, const QColor &accent, QWidget *parent)
    : QFrame(parent) {
    setObjectName("kpi");
    setStyleSheet(QString("QFrame#kpi{background:white;border:1px solid #d3e4f0;"
                          "border-left:4px solid %1;border-radius:8px;}").arg(accent.name()));

    auto *v = new QVBoxLayout(this);
    v->setContentsMargins(14, 4, 12, 4);
    v->setSpacing(0);
    m_value = new QLabel("0");
    m_value->setObjectName("kpiValue");
    auto *c = new QLabel(caption);
    c->setObjectName("kpiCaption");
    v->addWidget(m_value);
    v->addWidget(c);

    m_anim = new QVariantAnimation(this);
    m_anim->setDuration(900);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_anim, &QVariantAnimation::valueChanged, this, [this](const QVariant &val) {
        m_shown = val.toInt();
        m_value->setText(WF::fmt(m_shown));
    });
}

void KpiCard::setValue(int value) {
    m_anim->stop();
    m_anim->setStartValue(m_shown);
    m_anim->setEndValue(value);
    m_anim->start();
}
