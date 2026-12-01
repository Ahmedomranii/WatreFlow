#pragma once
#include <QWidget>
#include <QVector>

class QComboBox;
class QDateTimeEdit;
class QFrame;
class QLabel;
class QLineEdit;
class QModelIndex;
class QSpinBox;
class QTableView;
class BarChartWidget;
class ConveyorWidget;
class KpiCard;
class TankWidget;
class LotModel;
class LotFilterProxy;
struct Lot;

class ProductionPage : public QWidget {
    Q_OBJECT
public:
    explicit ProductionPage(QWidget *parent = nullptr);

protected:
    void showEvent(QShowEvent *event) override; // fondu à l'ouverture de la page

private slots:
    void onCurrentRowChanged(const QModelIndex &current);
    void addLot();
    void saveLot();
    void deleteLot();
    void removeFromStock(); // sortie de stock
    void exportPdf();
    void showStats();
    void applyFilters();
    void applySort();
    void refreshDashboard();

private:
    void buildUi();
    void showMessage(const QString &texte, int duree = 0);
    QWidget *buildProductionPage();
    void fadeIn(QWidget *w, int duration);
    QFrame *makeCard();

    void fillForm(const Lot &lot);
    void resetForm();
    bool readForm(Lot &out);
    void selectLotById(int id);
    int latestStock(const QString &product) const; // stock actuel d'un produit
    void alertIfLow(const Lot &lot);               // alerte si stock < seuil

    LotModel *m_model = nullptr;
    LotFilterProxy *m_proxy = nullptr;
    QString m_path;
    int m_currentId = -1;

    // liste
    QTableView *m_table = nullptr;
    QLineEdit *m_search = nullptr;
    QComboBox *m_productFilter = nullptr, *m_statusFilter = nullptr, *m_sortCombo = nullptr;
    QComboBox *m_lineFilter = nullptr, *m_periodFilter = nullptr;

    // formulaire
    QComboBox *f_product = nullptr, *f_line = nullptr, *f_status = nullptr;
    QSpinBox *f_produced = nullptr, *f_stock = nullptr, *f_threshold = nullptr;
    QLineEdit *f_operator = nullptr;
    QDateTimeEdit *f_date = nullptr;

    QLabel *m_statusLine = nullptr;

    // tableau de bord
    QLabel *m_subtitle = nullptr, *m_banner = nullptr;
    QVector<TankWidget *> m_tanks;
    ConveyorWidget *m_conveyor = nullptr;
    KpiCard *m_kpiProduced = nullptr, *m_kpiStock = nullptr,
            *m_kpiRunning = nullptr, *m_kpiLow = nullptr;
    BarChartWidget *m_chart = nullptr;
    QLabel *m_forecastText = nullptr, *m_recoLabel = nullptr;
};
