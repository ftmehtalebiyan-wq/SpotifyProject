#include "ArtistRepository.h"
using namespace std;
int ArtistRepository::save(Account entity)
{
    for (int i = 0; i < artists.size(); i++)
    {
        if (artists[i].getId() == entity.getId())
        {
            artists[i] = entity;
            return entity.getId();
        }
    }
    artists.push_back(entity);
    return entity.getId();
}
bool ArtistRepository::remove(int id)
{
    for (int i = 0; i < artists.size(); i++)
    {
        if (artists[i].getId() == id)
        {
            artists.erase(artists.begin() + i);
            return true;
        }
    }
    return false;
}
optional<Account> ArtistRepository::search(int id)
{
    for (int i = 0; i < artists.size(); i++)
    {
        if (artists[i].getId() == id)
        {
            return artists[i];
        }
    }
    return nullopt;
}
optional<Account> ArtistRepository::searchByUserName(string username)
{
    for (int i = 0; i < artists.size(); i++)
    {
        if (artists[i].getUsername() == username)
        {
            return artists[i];
        }
    }
    return nullopt;
}
