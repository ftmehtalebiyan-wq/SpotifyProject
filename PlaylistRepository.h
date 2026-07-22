#pragma once
#include "AbstractRepository.h"
#include "Playlist.h"
#include <vector>
#include <optional>
using namespace std;
class PlaylistRepository : public AbstractRepository<Playlist> {
private:
    vector<Playlist> playlistsList;
    vector<int> playlistSongIds;
    vector<int> songPlaylistIds;
public:
    int save(Playlist entity) override;
    bool remove(int id) override;
    optional<Playlist> search(int id) override;
    vector<Playlist> playlists(int listenerId);
    bool insertSong(int playlistId, int songId);
    bool removeSong(int playlistId, int songId);
    vector<int> getSongIds(int playlistId);
};