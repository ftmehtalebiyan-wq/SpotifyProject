#pragma once
#include "AbstractRepository.h"
#include "Album.h"
#include <vector>
#include <optional>
using namespace std;
class AlbumRepository : public AbstractRepository<Album>
{
private:
    vector<Album> albumsList;
public:
    int save(Album entity) override;
    bool remove(int id) override;
    optional<Album> search(int id) override;
    vector<Album> albums(int artistId);
};
