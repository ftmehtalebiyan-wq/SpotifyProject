#pragma once
#include <string>
using namespace std;
class Account
{
private:
    int id;
    string name;
    string username;
    string bio;
    string role;
    string password;
public:
    Account();
    Account(int id, string name, string username, string bio, string role, string password);
    int getId() const;
    string getName() const;
    string getUsername() const;
    string getBio() const;
    string getRole() const;
    string getPassword() const;
    void setId(int newId);
    void setName(string newName);
    void setUsername(string newUsername);
    void setBio(string newBio);
    void setRole(string newRole);
    void setPassword(string newPassword);
};

