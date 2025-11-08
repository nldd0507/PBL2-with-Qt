#ifndef ACCOUNTMANAGER_H
#define ACCOUNTMANAGER_H

#include <string>
#include <vector>
#include <fstream>
#include <sstream>

struct Account {
    std::string id;
    std::string username;
    std::string password;
};

class AccountManager {
public:
  
    static void loadAccounts(const std::string& filename = "data/accounts/accounts.txt");
    static std::string checkLogin(const std::string& username, const std::string& password);
    static void updatePassword(const std::string &id, const std::string& newPass);
private:
    static std::vector<Account> allAccounts_;
    static void saveCredentialsToFile();
};

#endif 