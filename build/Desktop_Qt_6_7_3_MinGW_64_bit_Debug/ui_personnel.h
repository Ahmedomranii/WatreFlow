/********************************************************************************
** Form generated from reading UI file 'personnel.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PERSONNEL_H
#define UI_PERSONNEL_H

#include <QtCore/QDate>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Personnel
{
public:
    QHBoxLayout *layoutPrincipal;
    QFrame *sidebar;
    QVBoxLayout *layoutSidebar;
    QLabel *labelLogo;
    QListWidget *menuLateral;
    QWidget *contenu;
    QVBoxLayout *layoutContenu;
    QHBoxLayout *layoutEntete;
    QLabel *labelTitre;
    QSpacerItem *spacerEntete;
    QLabel *labelInfo;
    QFrame *frameAlerte;
    QHBoxLayout *layoutAlerte;
    QLabel *labelAlerte;
    QHBoxLayout *layoutRecherche;
    QLineEdit *lineEditRecherche;
    QComboBox *comboDepartement;
    QComboBox *comboTri;
    QPushButton *btnExporter;
    QHBoxLayout *layoutMilieu;
    QFrame *cardListe;
    QVBoxLayout *layoutCardListe;
    QLabel *labelTitreListe;
    QTableView *tableEmployes;
    QFrame *cardFiche;
    QVBoxLayout *layoutCardFiche;
    QLabel *labelTitreFiche;
    QGridLayout *gridFiche;
    QLabel *lblNom;
    QLabel *lblPrenom;
    QLineEdit *lineEditNom;
    QLineEdit *lineEditPrenom;
    QLabel *lblPoste;
    QLabel *lblDepartement;
    QLineEdit *lineEditPoste;
    QComboBox *comboDepartementFiche;
    QLabel *lblDate;
    QLabel *lblTel;
    QDateEdit *dateEditEmbauche;
    QLineEdit *lineEditTelephone;
    QLabel *lblShift;
    QLabel *lblStatut;
    QComboBox *comboShift;
    QComboBox *comboStatut;
    QLabel *lblMail;
    QLineEdit *lineEditMail;
    QHBoxLayout *layoutBoutons;
    QPushButton *btnAjouter;
    QPushButton *btnEnregistrer;
    QPushButton *btnSupprimer;
    QSpacerItem *spacerBoutons;
    QSpacerItem *spacerFiche;
    QHBoxLayout *layoutBas;
    QFrame *cardPlanning;
    QVBoxLayout *layoutCardPlanning;
    QLabel *labelTitrePlanning;
    QTableWidget *tablePlanning;
    QFrame *cardGraphique;
    QVBoxLayout *layoutCardGraphique;
    QLabel *labelTitreGraphique;
    QVBoxLayout *layoutGraphique;

    void setupUi(QWidget *Personnel)
    {
        if (Personnel->objectName().isEmpty())
            Personnel->setObjectName("Personnel");
        Personnel->resize(1240, 780);
        layoutPrincipal = new QHBoxLayout(Personnel);
        layoutPrincipal->setSpacing(0);
        layoutPrincipal->setObjectName("layoutPrincipal");
        layoutPrincipal->setContentsMargins(0, 0, 0, 0);
        sidebar = new QFrame(Personnel);
        sidebar->setObjectName("sidebar");
        sidebar->setMinimumSize(QSize(190, 0));
        sidebar->setMaximumSize(QSize(190, 16777215));
        layoutSidebar = new QVBoxLayout(sidebar);
        layoutSidebar->setSpacing(14);
        layoutSidebar->setObjectName("layoutSidebar");
        layoutSidebar->setContentsMargins(12, 12, 12, 12);
        labelLogo = new QLabel(sidebar);
        labelLogo->setObjectName("labelLogo");

        layoutSidebar->addWidget(labelLogo);

        menuLateral = new QListWidget(sidebar);
        new QListWidgetItem(menuLateral);
        new QListWidgetItem(menuLateral);
        new QListWidgetItem(menuLateral);
        new QListWidgetItem(menuLateral);
        new QListWidgetItem(menuLateral);
        new QListWidgetItem(menuLateral);
        new QListWidgetItem(menuLateral);
        new QListWidgetItem(menuLateral);
        menuLateral->setObjectName("menuLateral");

        layoutSidebar->addWidget(menuLateral);


        layoutPrincipal->addWidget(sidebar);

        contenu = new QWidget(Personnel);
        contenu->setObjectName("contenu");
        layoutContenu = new QVBoxLayout(contenu);
        layoutContenu->setSpacing(10);
        layoutContenu->setObjectName("layoutContenu");
        layoutContenu->setContentsMargins(16, 16, 16, 16);
        layoutEntete = new QHBoxLayout();
        layoutEntete->setObjectName("layoutEntete");
        labelTitre = new QLabel(contenu);
        labelTitre->setObjectName("labelTitre");

        layoutEntete->addWidget(labelTitre);

        spacerEntete = new QSpacerItem(20, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        layoutEntete->addItem(spacerEntete);

        labelInfo = new QLabel(contenu);
        labelInfo->setObjectName("labelInfo");

        layoutEntete->addWidget(labelInfo);


        layoutContenu->addLayout(layoutEntete);

        frameAlerte = new QFrame(contenu);
        frameAlerte->setObjectName("frameAlerte");
        layoutAlerte = new QHBoxLayout(frameAlerte);
        layoutAlerte->setObjectName("layoutAlerte");
        layoutAlerte->setContentsMargins(10, 10, 10, 10);
        labelAlerte = new QLabel(frameAlerte);
        labelAlerte->setObjectName("labelAlerte");
        labelAlerte->setTextFormat(Qt::RichText);
        labelAlerte->setWordWrap(true);

        layoutAlerte->addWidget(labelAlerte);


        layoutContenu->addWidget(frameAlerte);

        layoutRecherche = new QHBoxLayout();
        layoutRecherche->setObjectName("layoutRecherche");
        lineEditRecherche = new QLineEdit(contenu);
        lineEditRecherche->setObjectName("lineEditRecherche");

        layoutRecherche->addWidget(lineEditRecherche);

        comboDepartement = new QComboBox(contenu);
        comboDepartement->addItem(QString());
        comboDepartement->addItem(QString());
        comboDepartement->addItem(QString());
        comboDepartement->addItem(QString());
        comboDepartement->addItem(QString());
        comboDepartement->setObjectName("comboDepartement");

        layoutRecherche->addWidget(comboDepartement);

        comboTri = new QComboBox(contenu);
        comboTri->addItem(QString());
        comboTri->addItem(QString());
        comboTri->setObjectName("comboTri");

        layoutRecherche->addWidget(comboTri);

        btnExporter = new QPushButton(contenu);
        btnExporter->setObjectName("btnExporter");

        layoutRecherche->addWidget(btnExporter);

        layoutRecherche->setStretch(0, 3);
        layoutRecherche->setStretch(1, 1);
        layoutRecherche->setStretch(2, 1);

        layoutContenu->addLayout(layoutRecherche);

        layoutMilieu = new QHBoxLayout();
        layoutMilieu->setSpacing(12);
        layoutMilieu->setObjectName("layoutMilieu");
        cardListe = new QFrame(contenu);
        cardListe->setObjectName("cardListe");
        layoutCardListe = new QVBoxLayout(cardListe);
        layoutCardListe->setSpacing(8);
        layoutCardListe->setObjectName("layoutCardListe");
        layoutCardListe->setContentsMargins(12, 12, 12, 12);
        labelTitreListe = new QLabel(cardListe);
        labelTitreListe->setObjectName("labelTitreListe");

        layoutCardListe->addWidget(labelTitreListe);

        tableEmployes = new QTableView(cardListe);
        tableEmployes->setObjectName("tableEmployes");
        tableEmployes->setShowGrid(false);
        tableEmployes->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableEmployes->setAlternatingRowColors(true);
        tableEmployes->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableEmployes->horizontalHeader()->setStretchLastSection(true);
        tableEmployes->verticalHeader()->setVisible(false);

        layoutCardListe->addWidget(tableEmployes);

        layoutCardListe->setStretch(1, 1);

        layoutMilieu->addWidget(cardListe);

        cardFiche = new QFrame(contenu);
        cardFiche->setObjectName("cardFiche");
        layoutCardFiche = new QVBoxLayout(cardFiche);
        layoutCardFiche->setSpacing(8);
        layoutCardFiche->setObjectName("layoutCardFiche");
        layoutCardFiche->setContentsMargins(12, 12, 12, 12);
        labelTitreFiche = new QLabel(cardFiche);
        labelTitreFiche->setObjectName("labelTitreFiche");

        layoutCardFiche->addWidget(labelTitreFiche);

        gridFiche = new QGridLayout();
        gridFiche->setObjectName("gridFiche");
        gridFiche->setHorizontalSpacing(10);
        gridFiche->setVerticalSpacing(4);
        lblNom = new QLabel(cardFiche);
        lblNom->setObjectName("lblNom");

        gridFiche->addWidget(lblNom, 0, 0, 1, 1);

        lblPrenom = new QLabel(cardFiche);
        lblPrenom->setObjectName("lblPrenom");

        gridFiche->addWidget(lblPrenom, 0, 1, 1, 1);

        lineEditNom = new QLineEdit(cardFiche);
        lineEditNom->setObjectName("lineEditNom");

        gridFiche->addWidget(lineEditNom, 1, 0, 1, 1);

        lineEditPrenom = new QLineEdit(cardFiche);
        lineEditPrenom->setObjectName("lineEditPrenom");

        gridFiche->addWidget(lineEditPrenom, 1, 1, 1, 1);

        lblPoste = new QLabel(cardFiche);
        lblPoste->setObjectName("lblPoste");

        gridFiche->addWidget(lblPoste, 2, 0, 1, 1);

        lblDepartement = new QLabel(cardFiche);
        lblDepartement->setObjectName("lblDepartement");

        gridFiche->addWidget(lblDepartement, 2, 1, 1, 1);

        lineEditPoste = new QLineEdit(cardFiche);
        lineEditPoste->setObjectName("lineEditPoste");

        gridFiche->addWidget(lineEditPoste, 3, 0, 1, 1);

        comboDepartementFiche = new QComboBox(cardFiche);
        comboDepartementFiche->addItem(QString());
        comboDepartementFiche->addItem(QString());
        comboDepartementFiche->addItem(QString());
        comboDepartementFiche->addItem(QString());
        comboDepartementFiche->setObjectName("comboDepartementFiche");

        gridFiche->addWidget(comboDepartementFiche, 3, 1, 1, 1);

        lblDate = new QLabel(cardFiche);
        lblDate->setObjectName("lblDate");

        gridFiche->addWidget(lblDate, 4, 0, 1, 1);

        lblTel = new QLabel(cardFiche);
        lblTel->setObjectName("lblTel");

        gridFiche->addWidget(lblTel, 4, 1, 1, 1);

        dateEditEmbauche = new QDateEdit(cardFiche);
        dateEditEmbauche->setObjectName("dateEditEmbauche");
        dateEditEmbauche->setCalendarPopup(true);
        dateEditEmbauche->setDate(QDate(2026, 10, 3));

        gridFiche->addWidget(dateEditEmbauche, 5, 0, 1, 1);

        lineEditTelephone = new QLineEdit(cardFiche);
        lineEditTelephone->setObjectName("lineEditTelephone");

        gridFiche->addWidget(lineEditTelephone, 5, 1, 1, 1);

        lblShift = new QLabel(cardFiche);
        lblShift->setObjectName("lblShift");

        gridFiche->addWidget(lblShift, 6, 0, 1, 1);

        lblStatut = new QLabel(cardFiche);
        lblStatut->setObjectName("lblStatut");

        gridFiche->addWidget(lblStatut, 6, 1, 1, 1);

        comboShift = new QComboBox(cardFiche);
        comboShift->addItem(QString());
        comboShift->addItem(QString());
        comboShift->addItem(QString());
        comboShift->setObjectName("comboShift");

        gridFiche->addWidget(comboShift, 7, 0, 1, 1);

        comboStatut = new QComboBox(cardFiche);
        comboStatut->addItem(QString());
        comboStatut->addItem(QString());
        comboStatut->addItem(QString());
        comboStatut->setObjectName("comboStatut");

        gridFiche->addWidget(comboStatut, 7, 1, 1, 1);

        lblMail = new QLabel(cardFiche);
        lblMail->setObjectName("lblMail");

        gridFiche->addWidget(lblMail, 8, 0, 1, 2);

        lineEditMail = new QLineEdit(cardFiche);
        lineEditMail->setObjectName("lineEditMail");

        gridFiche->addWidget(lineEditMail, 9, 0, 1, 2);


        layoutCardFiche->addLayout(gridFiche);

        layoutBoutons = new QHBoxLayout();
        layoutBoutons->setObjectName("layoutBoutons");
        btnAjouter = new QPushButton(cardFiche);
        btnAjouter->setObjectName("btnAjouter");

        layoutBoutons->addWidget(btnAjouter);

        btnEnregistrer = new QPushButton(cardFiche);
        btnEnregistrer->setObjectName("btnEnregistrer");

        layoutBoutons->addWidget(btnEnregistrer);

        btnSupprimer = new QPushButton(cardFiche);
        btnSupprimer->setObjectName("btnSupprimer");

        layoutBoutons->addWidget(btnSupprimer);

        spacerBoutons = new QSpacerItem(20, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        layoutBoutons->addItem(spacerBoutons);


        layoutCardFiche->addLayout(layoutBoutons);

        spacerFiche = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        layoutCardFiche->addItem(spacerFiche);


        layoutMilieu->addWidget(cardFiche);

        layoutMilieu->setStretch(0, 5);
        layoutMilieu->setStretch(1, 3);

        layoutContenu->addLayout(layoutMilieu);

        layoutBas = new QHBoxLayout();
        layoutBas->setSpacing(12);
        layoutBas->setObjectName("layoutBas");
        cardPlanning = new QFrame(contenu);
        cardPlanning->setObjectName("cardPlanning");
        layoutCardPlanning = new QVBoxLayout(cardPlanning);
        layoutCardPlanning->setSpacing(8);
        layoutCardPlanning->setObjectName("layoutCardPlanning");
        layoutCardPlanning->setContentsMargins(12, 12, 12, 12);
        labelTitrePlanning = new QLabel(cardPlanning);
        labelTitrePlanning->setObjectName("labelTitrePlanning");

        layoutCardPlanning->addWidget(labelTitrePlanning);

        tablePlanning = new QTableWidget(cardPlanning);
        if (tablePlanning->columnCount() < 6)
            tablePlanning->setColumnCount(6);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tablePlanning->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tablePlanning->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tablePlanning->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tablePlanning->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tablePlanning->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tablePlanning->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        tablePlanning->setObjectName("tablePlanning");
        tablePlanning->setShowGrid(false);
        tablePlanning->setSelectionBehavior(QAbstractItemView::SelectRows);
        tablePlanning->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tablePlanning->horizontalHeader()->setStretchLastSection(true);
        tablePlanning->verticalHeader()->setVisible(false);

        layoutCardPlanning->addWidget(tablePlanning);

        layoutCardPlanning->setStretch(1, 1);

        layoutBas->addWidget(cardPlanning);

        cardGraphique = new QFrame(contenu);
        cardGraphique->setObjectName("cardGraphique");
        layoutCardGraphique = new QVBoxLayout(cardGraphique);
        layoutCardGraphique->setSpacing(8);
        layoutCardGraphique->setObjectName("layoutCardGraphique");
        layoutCardGraphique->setContentsMargins(12, 12, 12, 12);
        labelTitreGraphique = new QLabel(cardGraphique);
        labelTitreGraphique->setObjectName("labelTitreGraphique");

        layoutCardGraphique->addWidget(labelTitreGraphique);

        layoutGraphique = new QVBoxLayout();
        layoutGraphique->setObjectName("layoutGraphique");
        layoutGraphique->setContentsMargins(0, 0, 0, 0);

        layoutCardGraphique->addLayout(layoutGraphique);

        layoutCardGraphique->setStretch(1, 1);

        layoutBas->addWidget(cardGraphique);

        layoutBas->setStretch(0, 5);
        layoutBas->setStretch(1, 3);

        layoutContenu->addLayout(layoutBas);

        layoutContenu->setStretch(3, 3);
        layoutContenu->setStretch(4, 2);

        layoutPrincipal->addWidget(contenu);

        layoutPrincipal->setStretch(1, 1);

        retranslateUi(Personnel);

        QMetaObject::connectSlotsByName(Personnel);
    } // setupUi

    void retranslateUi(QWidget *Personnel)
    {
        labelLogo->setText(QCoreApplication::translate("Personnel", "WaterFlow", nullptr));

        const bool __sortingEnabled = menuLateral->isSortingEnabled();
        menuLateral->setSortingEnabled(false);
        QListWidgetItem *___qlistwidgetitem = menuLateral->item(0);
        ___qlistwidgetitem->setText(QCoreApplication::translate("Personnel", "Tableau de bord", nullptr));
        QListWidgetItem *___qlistwidgetitem1 = menuLateral->item(1);
        ___qlistwidgetitem1->setText(QCoreApplication::translate("Personnel", "Personnel", nullptr));
        QListWidgetItem *___qlistwidgetitem2 = menuLateral->item(2);
        ___qlistwidgetitem2->setText(QCoreApplication::translate("Personnel", "\303\211quipements", nullptr));
        QListWidgetItem *___qlistwidgetitem3 = menuLateral->item(3);
        ___qlistwidgetitem3->setText(QCoreApplication::translate("Personnel", "Production & stocks", nullptr));
        QListWidgetItem *___qlistwidgetitem4 = menuLateral->item(4);
        ___qlistwidgetitem4->setText(QCoreApplication::translate("Personnel", "Commandes", nullptr));
        QListWidgetItem *___qlistwidgetitem5 = menuLateral->item(5);
        ___qlistwidgetitem5->setText(QCoreApplication::translate("Personnel", "Livraisons", nullptr));
        QListWidgetItem *___qlistwidgetitem6 = menuLateral->item(6);
        ___qlistwidgetitem6->setText(QCoreApplication::translate("Personnel", "Statistiques", nullptr));
        QListWidgetItem *___qlistwidgetitem7 = menuLateral->item(7);
        ___qlistwidgetitem7->setText(QCoreApplication::translate("Personnel", "Alertes", nullptr));
        menuLateral->setSortingEnabled(__sortingEnabled);

        labelTitre->setText(QCoreApplication::translate("Personnel", "Gestion du personnel", nullptr));
        labelInfo->setText(QCoreApplication::translate("Personnel", "Responsable RH \302\267 0 employ\303\251", nullptr));
        labelInfo->setStyleSheet(QCoreApplication::translate("Personnel", "color:#5B6B7B; font-size:8pt;", nullptr));
        labelAlerte->setText(QCoreApplication::translate("Personnel", "<b>Alertes assiduit\303\251 :</b> aucune alerte pour le moment. Les employ\303\251s d\303\251passant le seuil d'absences configur\303\251 appara\303\256tront ici.", nullptr));
        lineEditRecherche->setPlaceholderText(QCoreApplication::translate("Personnel", "Rechercher un employ\303\251 (nom, pr\303\251nom)\342\200\246", nullptr));
        comboDepartement->setItemText(0, QCoreApplication::translate("Personnel", "Tous les d\303\251partements", nullptr));
        comboDepartement->setItemText(1, QCoreApplication::translate("Personnel", "Production", nullptr));
        comboDepartement->setItemText(2, QCoreApplication::translate("Personnel", "Maintenance", nullptr));
        comboDepartement->setItemText(3, QCoreApplication::translate("Personnel", "Logistique", nullptr));
        comboDepartement->setItemText(4, QCoreApplication::translate("Personnel", "Qualit\303\251", nullptr));

        comboTri->setItemText(0, QCoreApplication::translate("Personnel", "Trier par nom (A \342\206\222 Z)", nullptr));
        comboTri->setItemText(1, QCoreApplication::translate("Personnel", "Trier par nom (Z \342\206\222 A)", nullptr));

        btnExporter->setText(QCoreApplication::translate("Personnel", "Attestation de pr\303\251sence (PDF)", nullptr));
        labelTitreListe->setText(QCoreApplication::translate("Personnel", "Liste des employ\303\251s", nullptr));
        labelTitreFiche->setText(QCoreApplication::translate("Personnel", "Fiche employ\303\251 \342\200\224 Modifier", nullptr));
        lblNom->setText(QCoreApplication::translate("Personnel", "Nom", nullptr));
        lblNom->setStyleSheet(QCoreApplication::translate("Personnel", "color:#5B6B7B; font-size:8pt;", nullptr));
        lblPrenom->setText(QCoreApplication::translate("Personnel", "Pr\303\251nom", nullptr));
        lblPrenom->setStyleSheet(QCoreApplication::translate("Personnel", "color:#5B6B7B; font-size:8pt;", nullptr));
        lineEditNom->setText(QString());
        lineEditPrenom->setText(QString());
        lblPoste->setText(QCoreApplication::translate("Personnel", "Poste", nullptr));
        lblPoste->setStyleSheet(QCoreApplication::translate("Personnel", "color:#5B6B7B; font-size:8pt;", nullptr));
        lblDepartement->setText(QCoreApplication::translate("Personnel", "D\303\251partement", nullptr));
        lblDepartement->setStyleSheet(QCoreApplication::translate("Personnel", "color:#5B6B7B; font-size:8pt;", nullptr));
        lineEditPoste->setText(QString());
        comboDepartementFiche->setItemText(0, QCoreApplication::translate("Personnel", "Production", nullptr));
        comboDepartementFiche->setItemText(1, QCoreApplication::translate("Personnel", "Maintenance", nullptr));
        comboDepartementFiche->setItemText(2, QCoreApplication::translate("Personnel", "Logistique", nullptr));
        comboDepartementFiche->setItemText(3, QCoreApplication::translate("Personnel", "Qualit\303\251", nullptr));

        lblDate->setText(QCoreApplication::translate("Personnel", "Date d'embauche", nullptr));
        lblDate->setStyleSheet(QCoreApplication::translate("Personnel", "color:#5B6B7B; font-size:8pt;", nullptr));
        lblTel->setText(QCoreApplication::translate("Personnel", "T\303\251l\303\251phone", nullptr));
        lblTel->setStyleSheet(QCoreApplication::translate("Personnel", "color:#5B6B7B; font-size:8pt;", nullptr));
        dateEditEmbauche->setDisplayFormat(QCoreApplication::translate("Personnel", "dd/MM/yyyy", nullptr));
        lineEditTelephone->setText(QString());
        lblShift->setText(QCoreApplication::translate("Personnel", "Shift assign\303\251", nullptr));
        lblShift->setStyleSheet(QCoreApplication::translate("Personnel", "color:#5B6B7B; font-size:8pt;", nullptr));
        lblStatut->setText(QCoreApplication::translate("Personnel", "Statut", nullptr));
        lblStatut->setStyleSheet(QCoreApplication::translate("Personnel", "color:#5B6B7B; font-size:8pt;", nullptr));
        comboShift->setItemText(0, QCoreApplication::translate("Personnel", "Matin", nullptr));
        comboShift->setItemText(1, QCoreApplication::translate("Personnel", "Apr\303\250s-midi", nullptr));
        comboShift->setItemText(2, QCoreApplication::translate("Personnel", "Nuit", nullptr));

        comboStatut->setItemText(0, QCoreApplication::translate("Personnel", "Actif", nullptr));
        comboStatut->setItemText(1, QCoreApplication::translate("Personnel", "En cong\303\251", nullptr));
        comboStatut->setItemText(2, QCoreApplication::translate("Personnel", "Suspendu", nullptr));

        lblMail->setText(QCoreApplication::translate("Personnel", "E-mail", nullptr));
        lblMail->setStyleSheet(QCoreApplication::translate("Personnel", "color:#5B6B7B; font-size:8pt;", nullptr));
        lineEditMail->setPlaceholderText(QCoreApplication::translate("Personnel", "prenom.nom@societe.com", nullptr));
        btnAjouter->setText(QCoreApplication::translate("Personnel", "Ajouter", nullptr));
        btnEnregistrer->setText(QCoreApplication::translate("Personnel", "Enregistrer", nullptr));
        btnSupprimer->setText(QCoreApplication::translate("Personnel", "Supprimer", nullptr));
        labelTitrePlanning->setText(QCoreApplication::translate("Personnel", "Planning par shift \342\200\224 semaine 40", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tablePlanning->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("Personnel", "Employ\303\251", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tablePlanning->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("Personnel", "Lun", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tablePlanning->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("Personnel", "Mar", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tablePlanning->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("Personnel", "Mer", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tablePlanning->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("Personnel", "Jeu", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tablePlanning->horizontalHeaderItem(5);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("Personnel", "Ven", nullptr));
        labelTitreGraphique->setText(QCoreApplication::translate("Personnel", "Effectif par d\303\251partement", nullptr));
        (void)Personnel;
    } // retranslateUi

};

namespace Ui {
    class Personnel: public Ui_Personnel {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PERSONNEL_H
