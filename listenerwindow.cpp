#include "listenerwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QStringList>
using namespace std;
listenerwindow::listenerwindow(int userId, ListenerRepository& lRepo, AlbumRepository& alRepo, SongRepository& sRepo, PlaylistRepository& pRepo, QWidget *parent): QWidget(parent), userId(userId), listenerRepo(lRepo), albumRepo(alRepo),
songRepo(sRepo), playlistRepo(pRepo)
{
    setWindowTitle("Listener Dashboard");
    resize(500, 400);
    playlistList = new QListWidget(this);
    createPlaylistBtn = new QPushButton("Create Playlist", this);
    addSongBtn = new QPushButton("Add Song", this);
    likeBtn = new QPushButton("Like Song", this);
    logoutBtn = new QPushButton("Logout", this);
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(playlistList);
    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->addWidget(createPlaylistBtn);
    btnLayout->addWidget(addSongBtn);
    btnLayout->addWidget(likeBtn);
    btnLayout->addWidget(logoutBtn);
    layout->addLayout(btnLayout);
    connect(createPlaylistBtn, &QPushButton::clicked, this, &listenerwindow::onCreatePlaylist);
    connect(addSongBtn, &QPushButton::clicked, this, &listenerwindow::onAddSong);
    connect(likeBtn, &QPushButton::clicked, this, &listenerwindow::onLike);
    connect(logoutBtn, &QPushButton::clicked, this, &listenerwindow::onLogout);
    refreshPlaylists();
}
listenerwindow::~listenerwindow() {}
void listenerwindow::refreshPlaylists()
{
    playlistList->clear();
    vector<Playlist> playlists = playlistRepo.playlists(userId);
    for (int i = 0; i < playlists.size(); i++) {
        playlistList->addItem(QString::fromStdString(playlists[i].getName()));
    }
}
void listenerwindow::onCreatePlaylist()
{
    QString name = QInputDialog::getText(this, "Create Playlist", "Playlist name:");
    if (!name.isEmpty()) {
        Playlist newPlaylist(name.toStdString(), userId, 0);
        int id = playlistRepo.save(newPlaylist);
        QMessageBox::information(this, "Success", "Playlist created with ID: " + QString::number(id));
        refreshPlaylists();
    }
}
void listenerwindow::onAddSong()
{
    vector<Playlist> playlists = playlistRepo.playlists(userId);
    if (playlists.empty()) {
        QMessageBox::warning(this, "Error", "You don't have any playlists!");
        return;
    }
    QStringList items;
    for (int i = 0; i < playlists.size(); i++) {
        items << QString::fromStdString(playlists[i].getName());
    }
    bool ok;
    QString selected = QInputDialog::getItem(this, "Select Playlist", "Choose a playlist:", items, 0, false, &ok);
    if (!ok || selected.isEmpty()) {
        return;
    }
    int playlistId = -1;
    for (int i = 0; i < playlists.size(); i++) {
        if (QString::fromStdString(playlists[i].getName()) == selected) {
            playlistId = playlists[i].getPlaylistId();
            break;
        }
    }
    int songId = QInputDialog::getInt(this, "Add Song", "Enter song ID to add:", 1, 1, 1000, 1, &ok);
    if (!ok) {
        return;
    }
    if (playlistRepo.insertSong(playlistId, songId)) {
        QMessageBox::information(this, "Success", "Song added to playlist!");
    } else {
        QMessageBox::warning(this, "Error", "Song already in playlist or invalid ID!");
    }
}
void listenerwindow::onLike()
{
    bool ok;
    int songId = QInputDialog::getInt(this, "Like Song", "Enter song ID to like/unlike:", 1, 1, 1000, 1, &ok);
    if (ok) {
        if (listenerRepo.updateLiked(userId, songId)) {
            QMessageBox::information(this, "Success", "Song liked!");
        } else {
            QMessageBox::information(this, "Success", "Song unliked!");
        }
    }
}void listenerwindow::onLogout()
{
    this->close();
}