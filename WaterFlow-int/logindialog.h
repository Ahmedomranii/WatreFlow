#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QApplication>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include "auth.h"
#include "recuperationdialog.h"

// Étape 2 de la connexion : saisie du code à 6 chiffres reçu par e-mail.
class VerificationDialog : public QDialog {
public:
    explicit VerificationDialog(const QString &mailDestinataire, QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("WaterFlow | Vérification");
        setFixedSize(460, 340);
        auto *l = new QVBoxLayout(this);
        l->setContentsMargins(32, 28, 32, 24);
        l->setSpacing(10);
        auto *titre = new QLabel("Code de vérification"); titre->setObjectName("loginTitle");
        info = new QLabel; info->setWordWrap(true);
        info->setText("Un code à 6 chiffres vient d'être envoyé à\n" + masquer(mailDestinataire)
                      + "\nSaisissez-le pour terminer la connexion.");
        code = new QLineEdit; code->setMaxLength(6); code->setAlignment(Qt::AlignCenter);
        code->setPlaceholderText("______");
        code->setStyleSheet("font-size:20pt; letter-spacing:8px; font-weight:700;");
        code->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9]{0,6}"), code));
        auto *ok = new QPushButton("Valider"); ok->setObjectName("loginButton");
        renvoyer = new QPushButton("Renvoyer le code");
        renvoyer->setFlat(true);
        renvoyer->setCursor(Qt::PointingHandCursor);
        renvoyer->setStyleSheet("background:transparent; color:#2F6FDB; border:none;");
        message = new QLabel; message->setWordWrap(true); message->setStyleSheet("color:#C03945;");
        l->addWidget(titre); l->addWidget(info); l->addSpacing(6); l->addWidget(code);
        l->addWidget(ok); l->addWidget(renvoyer, 0, Qt::AlignLeft); l->addWidget(message); l->addStretch();

        connect(ok, &QPushButton::clicked, this, [this] { valider(); });
        connect(code, &QLineEdit::returnPressed, this, [this] { valider(); });
        connect(renvoyer, &QPushButton::clicked, this, [this] { renvoyerCode(); });
        code->setFocus();
    }

private:
    static QString masquer(const QString &mail) {          // exemple : d***@gmail.com
        const int at = mail.indexOf('@');
        if (at <= 1) return mail;
        return mail.left(1) + QString(qMin(at - 1, 5), '*') + mail.mid(at);
    }

    void valider() {
        if (code->text().size() != 6) { message->setText("Saisissez les 6 chiffres du code."); return; }
        switch (Session::verifierCode(code->text())) {
        case Session::ResultatCode::Valide:
            accept();
            break;
        case Session::ResultatCode::Incorrect:
            message->setText(QString("Code incorrect. Il vous reste %1 essai(s).").arg(Session::essaisRestants()));
            code->selectAll();
            break;
        case Session::ResultatCode::Expire:
            message->setText("Ce code a expiré. Cliquez sur « Renvoyer le code ».");
            break;
        case Session::ResultatCode::TropDEssais:
            message->setText("Trop d'essais. Cliquez sur « Renvoyer le code » pour en recevoir un nouveau.");
            break;
        }
    }

    void renvoyerCode() {
        QString err;
        QApplication::setOverrideCursor(Qt::WaitCursor);
        const bool ok = Session::envoyerCode(&err);
        QApplication::restoreOverrideCursor();
        if (ok) { message->setStyleSheet("color:#1E8E5A;"); message->setText("Un nouveau code vient d'être envoyé."); code->clear(); }
        else    { message->setStyleSheet("color:#C03945;"); message->setText("Envoi impossible : " + err); }
    }

    QLabel *info{}, *message{};
    QLineEdit *code{};
    QPushButton *renvoyer{};
};

class LoginDialog : public QDialog {
public:
    explicit LoginDialog(QWidget *parent=nullptr) : QDialog(parent) {
        setObjectName("loginDialog");
        setWindowTitle("WaterFlow | Connexion");
        setFixedSize(820, 500);
        auto *root = new QHBoxLayout(this);
        root->setContentsMargins(0,0,0,0);
        root->setSpacing(0);

        auto *brand = new QFrame;
        brand->setObjectName("loginBrandPanel");
        brand->setMinimumWidth(320);
        auto *brandLayout = new QVBoxLayout(brand);
        brandLayout->setContentsMargins(34,34,34,34);
        brandLayout->setSpacing(16);
        auto *mark = new QLabel("W");
        mark->setObjectName("loginMark");
        mark->setAlignment(Qt::AlignCenter);
        mark->setFixedSize(58,58);
        auto *word = new QLabel("WaterFlow");
        word->setObjectName("brandWord");
        auto *tag = new QLabel("SMART OPERATIONS\nPEOPLE. PRODUCTION. PROGRESS.");
        tag->setObjectName("brandTag");
        tag->setWordWrap(true);
        auto *decor = new QLabel("✦   WORK SMARTER\n\n     Manage your team\n     with clarity and control.");
        decor->setStyleSheet("color:#E0E9F8;font-size:13pt;line-height:150%;");
        auto *bottom = new QLabel("WATERFLOW  •  v1.0");
        bottom->setStyleSheet("color:#8297B8;font-size:8pt;letter-spacing:1px;");
        brandLayout->addWidget(mark,0,Qt::AlignLeft);
        brandLayout->addSpacing(5);
        brandLayout->addWidget(word);
        brandLayout->addWidget(tag);
        brandLayout->addStretch();
        brandLayout->addWidget(decor);
        brandLayout->addStretch();
        brandLayout->addWidget(bottom);
        root->addWidget(brand,4);

        auto *right = new QWidget;
        auto *form = new QVBoxLayout(right);
        form->setContentsMargins(48,42,48,34);
        form->setSpacing(12);
        auto *welcome = new QLabel("Bienvenue");
        welcome->setObjectName("loginTitle");
        auto *sub = new QLabel("Connectez-vous à votre espace de gestion.");
        sub->setObjectName("loginSub");
        auto *userLabel = new QLabel("Adresse e-mail");
        userLabel->setObjectName("loginFieldLabel");
        user = new QLineEdit;
        user->setObjectName("loginUser");
        user->setPlaceholderText("exemple@gmail.com");
        user->setClearButtonEnabled(true);
        auto *passLabel = new QLabel("Mot de passe");
        passLabel->setObjectName("loginFieldLabel");
        pass = new QLineEdit;
        pass->setObjectName("loginPass");
        pass->setPlaceholderText("Saisir votre mot de passe");
        pass->setEchoMode(QLineEdit::Password);
        btn = new QPushButton("Se connecter   →");
        btn->setObjectName("loginButton");
        auto *oublie = new QPushButton("Mot de passe oublié ?");
        oublie->setFlat(true);
        oublie->setCursor(Qt::PointingHandCursor);
        oublie->setStyleSheet("background:transparent; color:#2F6FDB; text-align:left; border:none; padding:2px;");
        error = new QLabel;
        error->setStyleSheet("color:#C03945;");
        error->setWordWrap(true);
        auto *hint = new QLabel("Accès sécurisé : un code de vérification est envoyé par e-mail.");
        hint->setObjectName("loginHint");
        form->addStretch(1);
        form->addWidget(welcome);
        form->addWidget(sub);
        form->addSpacing(17);
        form->addWidget(userLabel);
        form->addWidget(user);
        form->addWidget(passLabel);
        form->addWidget(pass);
        form->addSpacing(6);
        form->addWidget(btn);
        form->addWidget(oublie, 0, Qt::AlignLeft);
        form->addWidget(error);
        form->addStretch(1);
        form->addWidget(hint);
        root->addWidget(right,5);

        connect(btn,&QPushButton::clicked,this,[this]{ login(); });
        connect(pass,&QLineEdit::returnPressed,this,[this]{ login(); });
        connect(oublie,&QPushButton::clicked,this,[this]{
            RecuperationDialog d(this, user->text().trimmed());
            d.exec();
        });
    }
private:
    void login() {
        error->clear();
        const QString u=user->text().trimmed(), p=pass->text();
        if (u.isEmpty() || p.isEmpty()) { error->setText("Veuillez remplir les deux champs."); return; }

        // Étape 1 : e-mail + mot de passe (table EMPLOYE ; le département fixe le menu accessible)
        switch (Session::verifierIdentifiants(u, p)) {
        case Session::Resultat::Refuse:
            error->setText("E-mail ou mot de passe incorrect.");
            return;
        case Session::Resultat::SansAcces:
            error->setText("Ce compte n'est rattaché à aucun menu : vérifiez le département de l'employé.");
            return;
        case Session::Resultat::Ok:
            break;
        }

        // Compte administrateur intégré : pas d'e-mail, donc pas de code
        if (!Session::codeRequis()) { Session::ouvrirSession(); accept(); return; }

        // Étape 2 : code de vérification envoyé par e-mail
        QString err;
        btn->setEnabled(false);
        QApplication::setOverrideCursor(Qt::WaitCursor);
        const bool envoye = Session::envoyerCode(&err);
        QApplication::restoreOverrideCursor();
        btn->setEnabled(true);
        if (!envoye) {
            Session::logout();
            error->setText("Le code de vérification n'a pas pu être envoyé : " + err);
            return;
        }
        VerificationDialog dlg(Session::emailCode(), this);
        if (dlg.exec() == QDialog::Accepted) accept();
        else { Session::logout(); pass->clear(); }
    }
    QLineEdit *user{}, *pass{};
    QPushButton *btn{};
    QLabel *error{};
};
