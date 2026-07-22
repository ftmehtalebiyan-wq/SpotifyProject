#include <iostream>
#include <string>
#include <optional>
#include "ArtistRepository.h"
#include "ListenerRepository.h"
#include "AlbumRepository.h"
#include "SongRepository.h"
#include "PlaylistRepository.h"
using namespace std;
void printMenu() {
    cout << "================================" << endl;
    cout << "1. Register" << endl;
    cout << "2. Login" << endl;
    cout << "3. Exit" << endl;
    cout << "================================" << endl;
    cout << "Choice: ";
}
void printArtistMenu() {
    cout << "================================" << endl;
    cout << "1. View Albums" << endl;
    cout << "2. Create Album" << endl;
    cout << "3. Create Song" << endl;
    cout << "4. Edit Song" << endl;
    cout << "5. Edit Album" << endl;
    cout << "6. Delete Song" << endl;
    cout << "7. Delete Album" << endl;
    cout << "8. Logout" << endl;
    cout << "================================" << endl;
    cout << "Choice: ";
}
void printListenerMenu() {
    cout << "================================" << endl;
    cout << "1. View Artists" << endl;
    cout << "2. View Playlists" << endl;
    cout << "3. Create Playlist" << endl;
    cout << "4. Edit Playlist" << endl;
    cout << "5. Delete Playlist" << endl;
    cout << "6. Add Song to Playlist" << endl;
    cout << "7. Remove Song from Playlist" << endl;
    cout << "8. Like Song" << endl;
    cout << "9. Logout" << endl;
    cout << "================================" << endl;
    cout << "Choice: ";
}
int main() {
    ArtistRepository artistRepo;
    ListenerRepository listenerRepo;
    AlbumRepository albumRepo;
    SongRepository songRepo;
    PlaylistRepository playlistRepo;
    int currentUserId = -1;
    string currentUserRole = "";
    while (true) {
        if (currentUserId == -1) {
            printMenu();
            int choice;
            cin >> choice;
            if (choice == 1) {
              string name, username, bio, password, role;
                cout << "Name: ";
                cin >> name;
                cout << "Username: ";
               cin >> username;
                cout << "Bio: ";
                cin >> bio;
                cout << "Password: ";
                cin >> password;
                cout << "Role (Artist/Listener): ";
                cin >> role;
                if (artistRepo.searchByUserName(username).has_value() ||  listenerRepo.searchByUserName(username).has_value()) {
                    cout << "Username already exists!" << endl;
                    continue;
                }
                int newId;
                if (role == "Artist") {
                    newId = artistRepo.save(Account(0, name, username, bio, role, password));
                    cout << "Artist registered with ID: " << newId << endl;
                }
                else if (role == "Listener") {
                    newId = listenerRepo.save(Account(0, name, username, bio, role, password));
                    Playlist favorite("Favorite Songs", newId, 0);
                    playlistRepo.save(favorite);
                    cout << "Listener registered with ID: " << newId << endl;
                }
                else {
                    cout << "Invalid role!" << endl;
                }
            }
            else if (choice == 2) {
                string username, password;
                cout << "Username: ";
                cin >> username;
                cout << "Password: ";
                cin >> password;
                optional<Account> artist = artistRepo.searchByUserName(username);
                if (artist.has_value() && artist.value().getPassword() == password) {
                    currentUserId = artist.value().getId();
                    currentUserRole = "Artist";
                    cout << "Welcome " << artist.value().getName() << "!" << endl;
                    continue;
                }
                optional<Account> listener = listenerRepo.searchByUserName(username);
                if (listener.has_value() && listener.value().getPassword() == password) {
                    currentUserId = listener.value().getId();
                    currentUserRole = "Listener";
                    cout << "Welcome " << listener.value().getName() << "!" << endl;
                    continue;
                }
                cout << "Invalid username or password!" << endl;
            }
            else if (choice == 3) {
                cout << "Goodbye!" << endl;
                break;
            }
        }
        else if (currentUserRole == "Artist") {
            printArtistMenu();
            int choice;
            cin >> choice;
            if (choice == 1) {
                vector<Album> albums = albumRepo.albums(currentUserId);
                if (albums.empty()) {
                    cout << "No albums found!" << endl;
                }
                else {
                    for (int i = 0; i < albums.size(); i++) {
                        cout << "Album: " << albums[i].getName() << " (ID: " << albums[i].getAlbumId() << ")" << endl;
                        vector<Song> songs = songRepo.getByAlbum(albums[i].getAlbumId());
                        for (int j = 0; j < songs.size(); j++) {
                            cout << "  - " << songs[j].getName() << endl;
                        }
                    }
                }
                vector<Song> singles = songRepo.singleSongs(currentUserId);
                if (!singles.empty()) {
                    cout << "Album: Singles" << endl;
                    for (int j = 0; j < singles.size(); j++) {
                        cout << "  - " << singles[j].getName() << endl;
                    }
                }
            }
            else if (choice == 2) {
                string name;
                cout << "Album name: ";
                cin >> name;
                Album newAlbum(name, 0, currentUserId);
                int id = albumRepo.save(newAlbum);
                cout << "Album created with ID: " << id << endl;
            }
            else if (choice == 3) {
                string name, genre;
                int releaseYear;
                cout << "Song name: ";
                cin >> name;
                cout << "Release year: ";
                cin >> releaseYear;
                cout << "Genre: ";
                cin >> genre;
                vector<Album> albums = albumRepo.albums(currentUserId);
                if (albums.empty()) {
                    cout << "No albums found. Song will be added as single." << endl;
                    Song newSong(name, releaseYear, genre, "", 0, currentUserId, 0);
                    int id = songRepo.save(newSong);
                    cout << "Song created with ID: " << id << endl;
                }
                else {
                    cout << "Your albums:" << endl;
                    for (int i = 0; i < albums.size(); i++) {
                        cout << i + 1 << ". " << albums[i].getName() << endl;
                    }
                    cout << "0. Single (no album)" << endl;
                    int albumChoice;
                    cout << "Select album: ";
                    cin >> albumChoice;
                    int albumId = 0;
                    if (albumChoice > 0 && albumChoice <= albums.size()) {
                        albumId = albums[albumChoice - 1].getAlbumId();
                    }
                    Song newSong(name, releaseYear, genre, "", 0, currentUserId, albumId);
                    int id = songRepo.save(newSong);
                    cout << "Song created with ID: " << id << endl;
                }
            }
            else if (choice == 4) {
                vector<Song> songs = songRepo.getByArtist(currentUserId);
                if (songs.empty()) {
                    cout << "No songs found!" << endl;
                    continue;
                }
                for (int i = 0; i < songs.size(); i++) {
                    cout << i + 1 << ". " << songs[i].getName() << endl;
                }
                int songChoice;
                cout << "Select song: ";
                cin >> songChoice;
                if (songChoice > 0 && songChoice <= songs.size()) {
                    Song song = songs[songChoice - 1];
                    string name, genre;
                    int releaseYear;
                    cout << "New name: ";
                    cin >> name;
                    cout << "New release year: ";
                    cin >> releaseYear;
                    cout << "New genre: ";
                    cin >> genre;
                    song.setName(name);
                    song.setReleaseYear(releaseYear);
                    song.setGenre(genre);
                    songRepo.save(song);
                    cout << "Song updated!" << endl;
                }
            }
            else if (choice == 5) {
                vector<Album> albums = albumRepo.albums(currentUserId);
                if (albums.empty()) {
                    cout << "No albums found!" << endl;
                    continue;
                }
                for (int i = 0; i < albums.size(); i++) {
                    cout << i + 1 << ". " << albums[i].getName() << endl;
                }
                int albumChoice;
                cout << "Select album: ";
                cin >> albumChoice;
                if (albumChoice > 0 && albumChoice <= albums.size()) {
                    Album album = albums[albumChoice - 1];
                    string name;
                    cout << "New name: ";
                    cin >> name;
                    album.setName(name);
                    albumRepo.save(album);
                    cout << "Album updated!" << endl;
                }
            }
            else if (choice == 6) {
                vector<Song> songs = songRepo.getByArtist(currentUserId);
                if (songs.empty()) {
                    cout << "No songs found!" << endl;
                    continue;
                }
                for (int i = 0; i < songs.size(); i++) {
                    cout << i + 1 << ". " << songs[i].getName() << endl;
                }
                int songChoice;
                cout << "Select song to delete: ";
                cin >> songChoice;
                if (songChoice > 0 && songChoice <= songs.size()) {
                    int songId = songs[songChoice - 1].getSongId();
                    if (songRepo.remove(songId)) {
                        cout << "Song deleted!" << endl;
                    }
                }
            }
            else if (choice == 7) {
                vector<Album> albums = albumRepo.albums(currentUserId);
                if (albums.empty()) {
                    cout << "No albums found!" << endl;
                    continue;
                }
                for (int i = 0; i < albums.size(); i++) {
                    cout << i + 1 << ". " << albums[i].getName() << endl;
                }
                int albumChoice;
                cout << "Select album to delete: ";
                cin >> albumChoice;
                if (albumChoice > 0 && albumChoice <= albums.size()) {
                    int albumId = albums[albumChoice - 1].getAlbumId();
                    vector<Song> songs = songRepo.getByAlbum(albumId);
                    for (int i = 0; i < songs.size(); i++) {
                        songRepo.remove(songs[i].getSongId());
                    }
                    if (albumRepo.remove(albumId)) {
                        cout << "Album and all its songs deleted!" << endl;
                    }
                }
            }
            else if (choice == 8) {
                currentUserId = -1;
                currentUserRole = "";
                cout << "Logged out!" << endl;
            }
        }
        else if (currentUserRole == "Listener") {
            printListenerMenu();
            int choice;
            cin >> choice;
            if (choice == 1) {
                cout << "View Artists (coming soon)" << endl;
            }
            else if (choice == 2) {
                vector<Playlist> playlists = playlistRepo.playlists(currentUserId);
                if (playlists.empty()) {
                    cout << "No playlists found!" << endl;
                }
                else {
                    for (int i = 0; i < playlists.size(); i++) {
                        cout << "Playlist: " << playlists[i].getName() << " (ID: " << playlists[i].getPlaylistId() << ")" << endl;
                        vector<int> songIds = playlistRepo.getSongIds(playlists[i].getPlaylistId());
                        for (int j = 0; j < songIds.size(); j++) {
                            optional<Song> song = songRepo.search(songIds[j]);
                            if (song.has_value()) {
                                cout << "  - " << song.value().getName() << endl;
                            }
                        }
                    }
                }
            }
            else if (choice == 3) {
                string name;
                cout << "Playlist name: ";
                cin >> name;
                Playlist newPlaylist(name, currentUserId, 0);
                int id = playlistRepo.save(newPlaylist);
                cout << "Playlist created with ID: " << id << endl;
            }
            else if (choice == 4) {
                vector<Playlist> playlists = playlistRepo.playlists(currentUserId);
                if (playlists.empty()) {
                    cout << "No playlists found!" << endl;
                    continue;
                }
                for (int i = 0; i < playlists.size(); i++) {
                    cout << i + 1 << ". " << playlists[i].getName() << endl;
                }
                int playlistChoice;
                cout << "Select playlist: ";
                cin >> playlistChoice;
                if (playlistChoice > 0 && playlistChoice <= playlists.size()) {
                    Playlist playlist = playlists[playlistChoice - 1];
                    string name;
                    cout << "New name: ";
                    cin >> name;
                    playlist.setName(name);
                    playlistRepo.save(playlist);
                    cout << "Playlist updated!" << endl;
                }
            }
            else if (choice == 5) {
                vector<Playlist> playlists = playlistRepo.playlists(currentUserId);
                if (playlists.empty()) {
                    cout << "No playlists found!" << endl;
                    continue;
                }
                for (int i = 0; i < playlists.size(); i++) {
                   cout << i + 1 << ". " << playlists[i].getName() << endl;
                }
                int playlistChoice;
                cout << "Select playlist to delete: ";
                cin >> playlistChoice;
                if (playlistChoice > 0 && playlistChoice <= playlists.size()) {
                    int playlistId = playlists[playlistChoice - 1].getPlaylistId();
                    if (playlistRepo.remove(playlistId)) {
                        cout << "Playlist deleted!" << endl;
                    }
                }
            }
            else if (choice == 6) {
                vector<Playlist> playlists = playlistRepo.playlists(currentUserId);
                if (playlists.empty()) {
                    cout << "No playlists found!" << endl;
                    continue;
                }
                for (int i = 0; i < playlists.size(); i++) {
                    cout << i + 1 << ". " << playlists[i].getName() << endl;
                }
                int playlistChoice;
                cout << "Select playlist: ";
                cin >> playlistChoice;
                if (playlistChoice > 0 && playlistChoice <= playlists.size()) {
                    int playlistId = playlists[playlistChoice - 1].getPlaylistId();
                    vector<Song> allSongs = songRepo.getByArtist(1);
                    cout << "Enter song ID to add: ";
                    int songId;
                    cin >> songId;
                    if (playlistRepo.insertSong(playlistId, songId)) {
                        cout << "Song added to playlist!" << endl;
                    }
                    else {
                        cout << "Song already in playlist!" << endl;
                    }
                }
            }
            else if (choice == 7) {
                vector<Playlist> playlists = playlistRepo.playlists(currentUserId);
                if (playlists.empty()) {
                    cout << "No playlists found!" << endl;
                    continue;
                }
                for (int i = 0; i < playlists.size(); i++) {
                    cout << i + 1 << ". " << playlists[i].getName() << endl;
                }
                int playlistChoice;
                cout << "Select playlist: ";
                cin >> playlistChoice;
                if (playlistChoice > 0 && playlistChoice <= playlists.size()) {
                    int playlistId = playlists[playlistChoice - 1].getPlaylistId();
                    vector<Song> songs = songRepo.getByPlaylist(playlistId);
                    if (songs.empty()) {
                        cout << "No songs in this playlist!" << endl;
                        continue;
                    }
                    for (int i = 0; i < songs.size(); i++) {
                        cout << i + 1 << ". " << songs[i].getName() << endl;
                    }
                    int songChoice;
                    cout << "Select song to remove: ";
                    cin >> songChoice;
                    if (songChoice > 0 && songChoice <= songs.size()) {
                        if (playlistRepo.removeSong(playlistId, songs[songChoice - 1].getSongId())) {
                            cout << "Song removed from playlist!" << endl;
                        }
                    }
                }
            }
            else if (choice == 8) {
                vector<int> likedIds = listenerRepo.getLikedSongIds(currentUserId);
                if (!likedIds.empty()) {
                    cout << "Your liked songs:" << endl;
                    for (int i = 0; i < likedIds.size(); i++) {
                        optional<Song> song = songRepo.search(likedIds[i]);
                        if (song.has_value()) {
                            cout << "  - " << song.value().getName() << endl;
                        }
                    }
                }
                cout << "Enter song ID to like/unlike: ";
                int songId;
                cin >> songId;
                if (listenerRepo.updateLiked(currentUserId, songId)) {
                    cout << "Song liked!" << endl;
                }
                else {
                    cout << "Song unliked!" << endl;
                }
            }
            else if (choice == 9) {
                currentUserId = -1;
                currentUserRole = "";
                cout << "Logged out!" << endl;
            }
        }
    }
    return 0;
}