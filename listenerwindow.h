#ifndef LISTENERWINDOW_H
#define LISTENERWINDOW_H
#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include "ListenerRepository.h"
#include "AlbumRepository.h"
#include "SongRepository.h"
#include "PlaylistRepository.h"
class listenerwindow : public QWidget
{
    Q_OBJECT
private:
    int userId;
    ListenerRepository& listenerRepo;
    AlbumRepository& albumRepo;
    SongRepository& songRepo;
    PlaylistRepository& playlistRepo;
    QListWidget* playlistList;
    QPushButton* createPlaylistBtn;
    QPushButton* addSongBtn;
    QPushButton* likeBtn;
    QPushButton* logoutBtn;
public:
    listenerwindow(int userId, ListenerRepository& lRepo, AlbumRepository& alRepo,SongRepository& sRepo, PlaylistRepository& pRepo, QWidget *parent = nullptr);
    ~listenerwindow();
private slots:
    void refreshPlaylists();
    void onCreatePlaylist();
    void onAddSong();
    void onLike();
    void onLogout();
};
#endif