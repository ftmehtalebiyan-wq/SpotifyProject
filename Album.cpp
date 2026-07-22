#include "Album.h"
Album::Album()
{
    name = "";
    albumId = 0;
    artistId = 0;
}
Album::Album(string name, int albumId, int artistId)
{
    this->name = name;
   this->albumId = albumId;
    this->artistId = artistId;
}
void Album::setName(string name)
{
    this->name = name;
}
string Album::getName() const
{
    return name;
}
void Album::setAlbumId(int albumId)
{
    this->albumId = albumId;
}
int Album::getAlbumId() const 
{
    return albumId;
}
void Album::setArtistId(int artistId)
{
    this->artistId = artistId;
}
int Album::getArtistId() const 
{
    return artistId;
}