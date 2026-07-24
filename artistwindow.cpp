#include "artistwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
using namespace std;
artistwindow::artistwindow(int userId, ArtistRepository& aRepo, AlbumRepository& alRepo,
  SongRepository& sRepo, PlaylistRepository& pRepo,QWidget *parent): QWidget(parent), userId(userId), artistRepo(aRepo), albumRepo(alRepo),
    songRepo(sRepo), playlistRepo(pRepo)
{
    setWindowTitle("Artist Dashboard");
    resize(500, 400);
    albumList = new QListWidget(this);
    createAlbumBtn = new QPushButton("Create Album", this);
    createSongBtn = new QPushButton("Create Song", this);
    logoutBtn = new QPushButton("Logout", this);
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(albumList);
    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->addWidget(createAlbumBtn);
    btnLayout->addWidget(createSongBtn);
    btnLayout->addWidget(logoutBtn);
    layout->addLayout(btnLayout);
    connect(createAlbumBtn, &QPushButton::clicked, this, &artistwindow::onCreateAlbum);
    connect(createSongBtn, &QPushButton::clicked, this, &artistwindow::onCreateSong);
    connect(logoutBtn, &QPushButton::clicked, this, &artistwindow::onLogout);
    refreshAlbums();
}
artistwindow::~artistwindow() {}
void artistwindow::refreshAlbums()
{
    albumList->clear();
    vector<Album> albums = albumRepo.albums(userId);
    for (int i = 0; i < albums.size(); i++) {
        albumList->addItem(QString::fromStdString(albums[i].getName()));
    }
}
void artistwindow::onCreateAlbum()
{
    QString name = QInputDialog::getText(this, "Create Album", "Album name:");
    if (!name.isEmpty()) {
        Album newAlbum(name.toStdString(), 0, userId);
        int id = albumRepo.save(newAlbum);
        QMessageBox::information(this, "Success", "Album created with ID: " + QString::number(id));
        refreshAlbums();
    }
}
void artistwindow::onCreateSong()
{
    QString name = QInputDialog::getText(this, "Create Song", "Song name:");
    if (!name.isEmpty()) {
        int year = QInputDialog::getInt(this, "Create Song", "Release year:", 2024, 1900, 2026);
        QString genre = QInputDialog::getText(this, "Create Song", "Genre:");
        Song newSong(name.toStdString(), year, genre.toStdString(), "", 0, userId, 0);
        int id = songRepo.save(newSong);
        QMessageBox::information(this, "Success", "Song created with ID: " + QString::number(id));
        refreshAlbums();
    }
}
void artistwindow::onLogout()
{
    this->close();
}