#include "SongRepository.h"
#include <algorithm>
using namespace std;
int SongRepository::save(Song entity) {
    for (int i = 0; i < songs.size(); i++) {
        if (songs[i].getSongId() == entity.getSongId()) {
            songs[i] = entity;
            return entity.getSongId();
        }
    }
    int newId;
    if (songs.empty()) {
        newId = 1;
    }
    else {
        newId = songs.back().getSongId() + 1;
    }
    entity.setSongId(newId);
    songs.push_back(entity);
    return newId;
}
bool SongRepository::remove(int id)
{
    for (int i = 0; i < songs.size(); i++)
    {
        if (songs[i].getSongId() == id)
        {
            songs.erase(songs.begin() + i);
            return true;
        }
    }
    return false;
}
optional<Song> SongRepository::search(int id)
{
    for (int i = 0; i < songs.size(); i++)
    {
        if (songs[i].getSongId() == id)
        {
            return songs[i];
        }
    }
    return nullopt;
}
vector<Song> SongRepository::singleSongs(int artistId)
{
    vector<Song> result;
    for (int i = 0; i < songs.size(); i++)
    {
        if (songs[i].getArtistId() == artistId && songs[i].getAlbumId() == 0)
        {
            result.push_back(songs[i]);
        }
    }
    return result;
}
vector<Song> SongRepository::getByAlbum(int albumId)
{
    vector<Song> result;
    for (int i = 0; i < songs.size(); i++)
    {
        if (songs[i].getAlbumId() == albumId)
        {
            result.push_back(songs[i]);
        }
    }
    return result;
}
vector<Song> SongRepository::getByArtist(int artistId)
{
    vector<Song> result;
    for (int i = 0; i < songs.size(); i++)
    {
        if (songs[i].getArtistId() == artistId)
        {
            result.push_back(songs[i]);
        }
    }
    return result;
}
vector<Song> SongRepository::getByPlaylist(int playlistId) {
    vector<Song> result;
    return result;
}
vector<Song> SongRepository::getByLikedSongs(int listenerId) {
    vector<Song> result;
    return result;
}