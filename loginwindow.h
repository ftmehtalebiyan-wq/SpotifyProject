#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H
#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include "ArtistRepository.h"
#include "ListenerRepository.h"
#include "AlbumRepository.h"
#include "SongRepository.h"
#include "PlaylistRepository.h"
class LoginWindow : public QWidget
{
    Q_OBJECT
private:
    QLabel* titleLabel;
    QLabel* nameLabel;
    QLineEdit* nameEdit;
    QLabel* usernameLabel;
    QLineEdit* usernameEdit;
    QLabel* bioLabel;
    QLineEdit* bioEdit;
    QLabel* passwordLabel;
    QLineEdit* passwordEdit;
    QLabel* roleLabel;
    QComboBox* roleCombo;
    QPushButton* loginBtn;
    QPushButton* registerBtn;
    QPushButton* exitBtn;
    ArtistRepository artistRepo;
    ListenerRepository listenerRepo;
    AlbumRepository albumRepo;
    SongRepository songRepo;
    PlaylistRepository playlistRepo;
public:
    LoginWindow(QWidget* parent = nullptr);
    ~LoginWindow();
private slots:
    void onLogin();
    void onRegister();
    void onExit();
};
#endif