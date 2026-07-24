#include "loginwindow.h"
#include "artistwindow.h"
#include "listenerwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <optional>
using namespace std;
LoginWindow::LoginWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("Spotify - Login");
    resize(400, 500);
    titleLabel = new QLabel("Spotify", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; margin: 10px;");
    nameLabel = new QLabel("Name:", this);
    nameEdit = new QLineEdit(this);
    usernameLabel = new QLabel("Username:", this);
    usernameEdit = new QLineEdit(this);
    bioLabel = new QLabel("Bio:", this);
    bioEdit = new QLineEdit(this);
    passwordLabel = new QLabel("Password:", this);
    passwordEdit = new QLineEdit(this);
    passwordEdit->setEchoMode(QLineEdit::Password);
    roleLabel = new QLabel("Role:", this);
    roleCombo = new QComboBox(this);
    roleCombo->addItem("Listener");
    roleCombo->addItem("Artist");
    loginBtn = new QPushButton("Login", this);
    registerBtn = new QPushButton("Register", this);
    exitBtn = new QPushButton("Exit", this);
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(nameLabel);
    mainLayout->addWidget(nameEdit);
    mainLayout->addWidget(usernameLabel);
    mainLayout->addWidget(usernameEdit);
    mainLayout->addWidget(bioLabel);
    mainLayout->addWidget(bioEdit);
    mainLayout->addWidget(passwordLabel);
    mainLayout->addWidget(passwordEdit);
    mainLayout->addWidget(roleLabel);
    mainLayout->addWidget(roleCombo);
    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->addWidget(loginBtn);
    btnLayout->addWidget(registerBtn);
    btnLayout->addWidget(exitBtn);
    mainLayout->addLayout(btnLayout);
    connect(loginBtn, &QPushButton::clicked, this, &LoginWindow::onLogin);
    connect(registerBtn, &QPushButton::clicked, this, &LoginWindow::onRegister);
    connect(exitBtn, &QPushButton::clicked, this, &LoginWindow::onExit);
}
LoginWindow::~LoginWindow() {}
void LoginWindow::onLogin()
{
    QString username = usernameEdit->text();
    QString password = passwordEdit->text();
    optional<Account> artist = artistRepo.searchByUserName(username.toStdString());
    if (artist.has_value() && artist.value().getPassword() == password.toStdString()) {
        artistwindow* artistWin = new artistwindow(artist.value().getId(), artistRepo, albumRepo, songRepo, playlistRepo);
        artistWin->show();
        this->close();
        return;
    }
    optional<Account> listener = listenerRepo.searchByUserName(username.toStdString());
    if (listener.has_value() && listener.value().getPassword() == password.toStdString()) {
        listenerwindow* listenerWin = new listenerwindow(listener.value().getId(), listenerRepo, albumRepo, songRepo, playlistRepo);
        listenerWin->show();
        this->close();
        return;
    }
    QMessageBox::warning(this, "Error", "Invalid username or password!");
}
void LoginWindow::onRegister()
{
    string name = nameEdit->text().toStdString();
    string username = usernameEdit->text().toStdString();
    string bio = bioEdit->text().toStdString();
    string password = passwordEdit->text().toStdString();
    string role = roleCombo->currentText().toStdString();
    if (name.empty() || username.empty() || password.empty()) {
        QMessageBox::warning(this, "Error", "Name, Username and Password are required!");
        return;
    }
    if (artistRepo.searchByUserName(username).has_value() ||listenerRepo.searchByUserName(username).has_value()) {
        QMessageBox::warning(this, "Error", "Username already exists!");
        return;
    }
    int newId;
    if (role == "Artist") {
        newId = artistRepo.save(Account(0, name, username, bio, role, password));
    } else {
        newId = listenerRepo.save(Account(0, name, username, bio, role, password));
        Playlist favorite("Favorite Songs", newId, 0);
        playlistRepo.save(favorite);
    }
    QMessageBox::information(this, "Success", "Registered with ID: " + QString::number(newId));
    nameEdit->clear();
    usernameEdit->clear();
    bioEdit->clear();
    passwordEdit->clear();
}
void LoginWindow::onExit()
{
    close();
}