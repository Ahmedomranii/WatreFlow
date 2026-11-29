#pragma once
#include "lot.h"
#include <QAbstractTableModel>
#include <QPair>
#include <QSortFilterProxyModel>
#include <QVector>

class LotModel : public QAbstractTableModel {
    Q_OBJECT
public:
    enum Column { ColId, ColDate, ColLine, ColProduct, ColProduced, ColStock,
                  ColThreshold, ColStatus, ColCount };
    enum Role { SortRole = Qt::UserRole + 1 };

    explicit LotModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QVariant headerData(int section, Qt::Orientation o, int role) const override;

    const QVector<Lot> &lots() const { return m_lots; }
    const Lot &lotAt(int row) const { return m_lots.at(row); }
    int rowOfId(int id) const;
    int nextId() const;

    // --- mode Oracle (par défaut : mode hors ligne avec fichier JSON local) ---
    bool dbMode() const { return m_db; }
    void setDbMode(bool on) { m_db = on; }
    bool reload();                              // relit la table PRODUCTION
    QString lastError() const { return m_error; }

    // CRUD : retournent false en cas d'erreur (voir lastError())
    bool addLot(Lot lot);                       // l'id est attribué ici (voir lastAddedId())
    bool updateLot(const Lot &lot);             // le lot est retrouvé grâce à son id
    bool removeLotById(int id);
    int lastAddedId() const { return m_lastAddedId; }

    // statistiques : quantité produite par produit (true) ou par ligne (false)
    QVector<QPair<QString, int>> totalsBy(bool byProduct) const;

    // mode hors ligne (JSON local + données de démonstration)
    bool load(const QString &path);
    bool save(const QString &path) const;
    void seedDemo();

signals:
    void lotsChanged(); // émis après toute modification (ajout/maj/suppression)

private:
    QVector<Lot> m_lots;
    bool m_db = false;
    QString m_error;
    int m_lastAddedId = -1;
};

// Filtrage : recherche texte + produit + statut
class LotFilterProxy : public QSortFilterProxyModel {
    Q_OBJECT
public:
    using QSortFilterProxyModel::QSortFilterProxyModel;
    void setSearch(const QString &s) { m_search = s.trimmed(); invalidateFilter(); }
    void setProduct(const QString &p) { m_product = p; invalidateFilter(); }
    void setStatus(const QString &s) { m_status = s; invalidateFilter(); }
    void setLine(const QString &l) { m_line = l; invalidateFilter(); }
    void setPeriodDays(int d) { m_days = d; invalidateFilter(); } // 0 = toutes les dates

protected:
    bool filterAcceptsRow(int row, const QModelIndex &parent) const override;

private:
    QString m_search, m_product, m_status, m_line; // vide = pas de filtre
    int m_days = 0;
};
