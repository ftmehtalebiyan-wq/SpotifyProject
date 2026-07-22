#pragma once
#include "AccountRepository.h"
#include "Account.h"
#include <vector>
#include <optional>
#include <string>
using namespace std;  
class ArtistRepository : public AccountRepository
{
private:
    vector<Account> artists;
public:
    int save(Account entity) override;
    bool remove(int id) override;
    optional<Account> search(int id) override;
    optional<Account> searchByUserName(string username) override;
};
