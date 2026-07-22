#pragma once
#include "AccountRepository.h"
#include "Account.h"
#include <vector>
#include <optional>
#include <string>
using namespace std;
class ListenerRepository : public AccountRepository {
private:
    vector<Account> listeners;
    vector<int> likedListenerIds;
    vector<int> likedSongIds;
public:
    int save(Account entity) override;
    bool remove(int id) override;
    optional<Account> search(int id) override;
    optional<Account> searchByUserName(string username) override;
    bool updateLiked(int listenerId, int songId);
    bool isLiked(int listenerId, int songId);
    vector<int> getLikedSongIds(int listenerId);
};