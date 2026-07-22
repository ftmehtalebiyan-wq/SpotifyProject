#pragma once
#include "AbstractRepository.h"
#include "Song.h"
#include <vector>
#include <optional>
using namespace std;
class SongRepository : public AbstractRepository<Song>
{
private:
    vector<Song> songs;
public:
    SongRepository() {}
    int save(Song entity) override;
    bool remove(int id) override;
    optional<Song> search(int id) override;
    vector<Song> singleSongs(int artistId);
    vector<Song> getByAlbum(int albumId);
    vector<Song> getByArtist(int artistId);
    vector<Song> getByPlaylist(int playlistId);
    vector<Song> getByLikedSongs(int listenerId);
};
