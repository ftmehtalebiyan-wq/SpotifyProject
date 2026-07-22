#include "ListenerRepository.h"
using namespace std;
int ListenerRepository::save(Account entity)
{
    for (int i = 0; i < listeners.size(); i++)
    {
        if (listeners[i].getId() == entity.getId())
        {
           listeners[i] = entity;
            return entity.getId();
        }
    }
    listeners.push_back(entity);
    return entity.getId();
}
bool ListenerRepository::remove(int id)
{
    for (int i = 0; i < listeners.size(); i++)
    {
        if (listeners[i].getId() == id)
        {
            listeners.erase(listeners.begin() + i);
            return true;
        }
    }
    return false;
}
optional<Account> ListenerRepository::search(int id)
{
    for (int i = 0; i < listeners.size(); i++)
    {
        if (listeners[i].getId() == id)
        {
            return listeners[i];
        }
    }
    return nullopt;
}
optional<Account> ListenerRepository::searchByUserName(string username)
{
    for (int i = 0; i < listeners.size(); i++)
    {
        if (listeners[i].getUsername() == username)
        {
            return listeners[i];
        }
    }
    return nullopt;
}
bool ListenerRepository::updateLiked(int listenerId, int songId)
{
    if (!search(listenerId).has_value()) {
        return false;
    }
    for (int i = 0; i < likedListenerIds.size(); i++){
        if (likedListenerIds[i] == listenerId && likedSongIds[i] == songId)
        {
            likedListenerIds.erase(likedListenerIds.begin() + i);
           likedSongIds.erase(likedSongIds.begin() + i);
            return true;
        }
    }
    likedListenerIds.push_back(listenerId);
    likedSongIds.push_back(songId);
    return true;
}
bool ListenerRepository::isLiked(int listenerId, int songId)
{
    for (int i = 0; i < likedListenerIds.size(); i++)
    {
        if (likedListenerIds[i] == listenerId && likedSongIds[i] == songId)
        {
           return true;
        }
    }
    return false;
}
vector<int> ListenerRepository::getLikedSongIds(int listenerId)
{
    vector<int> result;
    for (int i = 0; i < likedListenerIds.size(); i++)
    {
        if (likedListenerIds[i] == listenerId)
        {
            result.push_back(likedSongIds[i]);
        }
    }
    return result;
}
