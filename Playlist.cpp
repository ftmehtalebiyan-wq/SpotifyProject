#include "Playlist.h"
Playlist::Playlist()
{
    name = "";
    listenerId = 0;
    playlistId = 0;
}
Playlist::Playlist(string name, int listenerId, int playlistId)
{
    this->name = name;
    this->listenerId = listenerId;
    this->playlistId = playlistId;
}
void Playlist::setName(string name)
{
    this->name = name;
}
string Playlist::getName()
{
    return name;
}
void Playlist::setListenerId(int listenerId)
{
    this->listenerId = listenerId;
}
int Playlist::getListenerId()
{
    return listenerId;
}
void Playlist::setPlaylistId(int playlistId)
{
    this->playlistId = playlistId;
}
int Playlist::getPlaylistId()
{
    return playlistId;
}

