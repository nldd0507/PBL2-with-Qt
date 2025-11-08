#ifndef USERBASE_H
#define USERBASE_H

#include <string>
#include <vector>
#include <iostream>
#include <fstream>

class UserBase {
public:
    UserBase(const std::string &id, const std::string& username, const std::string& password)
        : id_(id), username_(username), password_(password) {
    }

    virtual ~UserBase() = default;

    // Getters
    std::string getId() const { return id_; }
    std::string getUsername() const { return username_; }
    std::string getPassword() const { return password_; }

    void setPassword(const std::string& password);

protected:
    std::string id_;
    std::string username_;
    std::string password_;
};

#endif // USERBASE_H