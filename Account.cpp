#include "Account.h"
using namespace std;    
Account::Account(): id(0), name(""), username(""), bio(""), role("Listener"), password("")
{}
Account::Account(int id, string name, string username, string bio, string role, string password): id(id), name(name), username(username), bio(bio), role(role), password(password)
{}
int Account::getId() const
{
    return id;
}
string Account::getName() const
{
    return name;
}
string Account::getUsername() const
{
    return username;
}
string Account::getBio() const
{
    return bio;
}
string Account::getRole() const
{
    return role;
}
string Account::getPassword() const
{
    return password;
}
void Account::setId(int newId)
{
    id = newId;
}
void Account::setName(string newName)
{
    name = newName;
}
void Account::setUsername(string newUsername)
{
    username = newUsername;
}
void Account::setBio(string newBio)
{
    bio = newBio;
}
void Account::setRole(string newRole)
{
    role = newRole;
}
void Account::setPassword(string newPassword)
{
    password = newPassword;
}