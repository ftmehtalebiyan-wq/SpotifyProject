#pragma once
#include <string>
   using namespace std;
    class Album
    {
    private:
        string name;
        int albumId;
        int artistId;
    public:
        Album();
        Album(string name, int albumId, int artistId);
        void setName(string name);
        string getName() const;
        void setAlbumId(int albumId);
        int getAlbumId() const;
        void setArtistId(int artistId);
        int getArtistId() const;
    };

