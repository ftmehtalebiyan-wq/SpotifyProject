#include "Song.h"
Song::Song()
{
    name = "";
    releaseYear = 0;
    genre = "";
    audioFileName = "";
    songId = 0;
    artistId = 0;
    albumId = 0;
}
Song::Song(string name, int releaseYear, string genre, string audioFileName, int songId, int artistId, int albumId)
{
    this->name = name;
    this->releaseYear = releaseYear;
    this->genre = genre;
    this->audioFileName = audioFileName;
    this->songId = songId;
    this->artistId = artistId;
    this->albumId = albumId;
}
void Song::setName(string name)
{
    this->name = name;
}
string Song::getName() const
{
    return name;
}
void Song::setReleaseYear(int releaseYear)
{
    this->releaseYear = releaseYear;
}
int Song::getReleaseYear() const
{
    return releaseYear;
}
void Song::setGenre(string genre)
{
    this->genre = genre;
}
string Song::getGenre() const
{
    return genre;
}
void Song::setAudioFileName(string audioFileName)
{
    this->audioFileName = audioFileName;
}
string Song::getAudioFileName() const 
{
    return audioFileName;
}
void Song::setSongId(int songId)
{
    this->songId = songId;
}
int Song::getSongId() const
{
    return songId;
}
void Song::setArtistId(int artistId)
{
    this->artistId = artistId;
}
int Song::getArtistId() const
{
    return artistId;
}
void Song::setAlbumId(int albumId)
{
    this->albumId = albumId;
}
int Song::getAlbumId() const
{
    return albumId;
}