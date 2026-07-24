#ifndef ARTISTWINDOW_H
#define ARTISTWINDOW_H
#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include "ArtistRepository.h"
#include "AlbumRepository.h"
#include "SongRepository.h"
#include "PlaylistRepository.h"
class artistwindow : public QWidget
{
    Q_OBJECT
private:
    int userId;
    ArtistRepository& artistRepo;
    AlbumRepository& albumRepo;
    SongRepository& songRepo;
    PlaylistRepository& playlistRepo;
    QListWidget* albumList;
    QPushButton* createAlbumBtn;
    QPushButton* createSongBtn;
    QPushButton* logoutBtn;
public:
    artistwindow(int userId, ArtistRepository& aRepo, AlbumRepository& alRepo,SongRepository& sRepo, PlaylistRepository& pRepo,QWidget *parent = nullptr);
    ~artistwindow();
private slots:
    void refreshAlbums();
    void onCreateAlbum();
    void onCreateSong();
    void onLogout();
};
#endif