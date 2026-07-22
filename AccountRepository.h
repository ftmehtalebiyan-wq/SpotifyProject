#pragma once
#include "AbstractRepository.h"
#include "Account.h"
#include <string>
#include <optional>
#include <vector>
using namespace std;
class AccountRepository : public AbstractRepository<Account>
{
public:
    virtual optional<Account> searchByUserName(string username) = 0;
};
