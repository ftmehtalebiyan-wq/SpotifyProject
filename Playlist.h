#pragma once
#include <string>
using namespace std;
class Playlist
{
private:
    string name;
    int listenerId;
    int playlistId;
public:
    Playlist();
    Playlist(string name, int listenerId, int playlistId);
    void setName(string name);
    string getName();
    void setListenerId(int listenerId);
    int getListenerId();
   void setPlaylistId(int playlistId);
    int getPlaylistId();
};

