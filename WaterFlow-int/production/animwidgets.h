#pragma once
#include <QColor>
#include <QFrame>
#include <QString>
#include <QWidget>

class QLabel;
class QTimer;
class QVariantAnimation;

// Réservoir de stock : le niveau monte/descend en douceur, avec une vague animée
class TankWidget : public QWidget {
    Q_OBJECT
public:
    explicit TankWidget(const QString &product, QWidget *parent = nullptr);
    void setLevel(int percent);
    QSize minimumSizeHint() const override { return {62, 104}; }

protected:
    void paintEvent(QPaintEvent *) override;
    void showEvent(QShowEvent *) override;
    void hideEvent(QHideEvent *) override;

private:
    QString m_name;
    int m_target = 0;
    double m_level = 0; // niveau affiché (animé)
    double m_phase = 0; // décalage de la vague
    QTimer *m_timer;
    QVariantAnimation *m_anim;
};

// Chaîne d'embouteillage : les bouteilles avancent, se remplissent et sont bouchées
class ConveyorWidget : public QWidget {
    Q_OBJECT
public:
    explicit ConveyorWidget(QWidget *parent = nullptr);
    void setState(bool running, const QString &title, const QString &detail);
    QSize minimumSizeHint() const override { return {400, 80}; }

protected:
    void paintEvent(QPaintEvent *) override;
    void showEvent(QShowEvent *) override;
    void hideEvent(QHideEvent *) override;

private:
    void updateTimer();

    bool m_running = false;
    QString m_title, m_detail;
    double m_offset = 0; // avance du tapis, en pixels
    QTimer *m_timer;
};

// Carte indicateur avec compteur animé
class KpiCard : public QFrame {
    Q_OBJECT
public:
    KpiCard(const QString &caption, const QColor &accent, QWidget *parent = nullptr);
    void setValue(int value);

private:
    QLabel *m_value;
    QVariantAnimation *m_anim;
    int m_shown = 0;
};
