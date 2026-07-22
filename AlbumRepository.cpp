#include "AlbumRepository.h"
using namespace std;
int AlbumRepository::save(Album entity) {
    for (int i = 0; i < albumsList.size(); i++) {
        if (albumsList[i].getAlbumId() == entity.getAlbumId()) {
            albumsList[i] = entity;
            return entity.getAlbumId();
        }
    }
    int newId;
    if (albumsList.empty()) {
        newId = 1;
    }
    else {
        newId = albumsList.back().getAlbumId() + 1;
    }
    entity.setAlbumId(newId);
    albumsList.push_back(entity);
    return newId;
}
bool AlbumRepository::remove(int id)
{
    for (int i = 0; i < albumsList.size(); i++)
    {
        if (albumsList[i].getAlbumId() == id)
        {
            albumsList.erase(albumsList.begin() + i);
            return true;
        }
    }
    return false;
}
optional<Album> AlbumRepository::search(int id)
{
    for (int i = 0; i < albumsList.size(); i++)
    {
        if (albumsList[i].getAlbumId() == id)
        {
            return albumsList[i];
        }
    }
    return nullopt;
}
vector<Album> AlbumRepository::albums(int artistId)
{
    vector<Album> result;
    for (int i = 0; i < albumsList.size(); i++)
    {
        if (albumsList[i].getArtistId() == artistId)
        {
            result.push_back(albumsList[i]);
        }
    }
    return result;
}
