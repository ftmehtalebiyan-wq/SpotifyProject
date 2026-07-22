#pragma once
#include <string>
using namespace std;
class Song
{
private:
   string name;
    int releaseYear;
    string genre;
    string audioFileName;
    int songId;
    int artistId;
    int albumId;
public:
    Song();
    Song(string name, int releaseYear, string genre, string audioFileName, int songId, int artistId, int albumId);
    void setName(string name);
    string getName() const ;
    void setReleaseYear(int releaseYear);
   int getReleaseYear() const ;
    void setGenre(string genre);
    string getGenre() const ;
    void setAudioFileName(string audioFileName);
    string getAudioFileName() const ;
    void setSongId(int songId);
    int getSongId() const;
    void setArtistId(int artistId);
    int getArtistId() const;
    void setAlbumId(int albumId);
    int getAlbumId() const;
};

