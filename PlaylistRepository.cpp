#include "PlaylistRepository.h"
using namespace std;
int PlaylistRepository::save(Playlist entity) {
    for (int i = 0; i < playlistsList.size(); i++) {
        if (playlistsList[i].getPlaylistId() == entity.getPlaylistId()) {
            playlistsList[i] = entity;
            return entity.getPlaylistId();
        }
    }
    int newId;
    if (playlistsList.empty()) {
        newId = 1;
    }
    else {
        newId = playlistsList.back().getPlaylistId() + 1;
    }
    entity.setPlaylistId(newId);
    playlistsList.push_back(entity);
    return newId;
}
bool PlaylistRepository::remove(int id)
{
    for (int i = 0; i < playlistsList.size(); i++)
    {
      if (playlistsList[i].getPlaylistId() == id)
        {
            playlistsList.erase(playlistsList.begin() + i);
            return true;
        }
    }
    return false;
}
optional<Playlist> PlaylistRepository::search(int id)
{
    for (int i = 0; i < playlistsList.size(); i++)
    {
        if (playlistsList[i].getPlaylistId() == id)
        {
            return playlistsList[i];
        }
    }
    return nullopt;
}
vector<Playlist> PlaylistRepository::playlists(int listenerId)
{
    vector<Playlist> result;
    for (int i = 0; i < playlistsList.size(); i++)
    {
        if (playlistsList[i].getListenerId() == listenerId)
        {
            result.push_back(playlistsList[i]);
        }
    }
    return result;
}
bool PlaylistRepository::insertSong(int playlistId, int songId)
{
    if (!search(playlistId).has_value())
    {
        return false;
    }
    for (int i = 0; i < playlistSongIds.size(); i++)
    {
        if (playlistSongIds[i] == playlistId && songPlaylistIds[i] == songId)
        {
            return false;
        }
    }
    playlistSongIds.push_back(playlistId);
    songPlaylistIds.push_back(songId);
    return true;
}
bool PlaylistRepository::removeSong(int playlistId, int songId)
{
    for (int i = 0; i < playlistSongIds.size(); i++)
    {
        if (playlistSongIds[i] == playlistId && songPlaylistIds[i] == songId)
        {
            playlistSongIds.erase(playlistSongIds.begin() + i);
            songPlaylistIds.erase(songPlaylistIds.begin() + i);
           return true;
        }
    }
    return false;
}
vector<int> PlaylistRepository::getSongIds(int playlistId)
{
    vector<int> result;
    for (int i = 0; i < playlistSongIds.size(); i++)
    {
        if (playlistSongIds[i] == playlistId)
        {
            result.push_back(songPlaylistIds[i]);
        }
    }
    return result;
}
