#include "AccountManager.h"
#include <iostream> 
#include <QDebug>
#include <fstream>
#include <algorithm>

std::vector<Account> AccountManager::allAccounts_;

void AccountManager::loadAccounts(const std::string& filename) {
    allAccounts_.clear();
    std::ifstream in(filename);
    if (!in) {
        std::cerr << "CRITICAL ERROR: Cannot open accounts file: " << filename << std::endl;
        return;
    }

    std::string line;
    std::getline(in, line); 

    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string id, user, pass;

       
        if (std::getline(ss, id, ';') &&
            std::getline(ss, user, ';') &&
            std::getline(ss, pass, ';'))
        {
            allAccounts_.push_back({ id, user, pass });
        }
    }
    in.close();
    std::cout << "AccountManager: Loaded " << allAccounts_.size() << " accounts." << std::endl;
}

std::string AccountManager::checkLogin(const std::string& username, const std::string& password) {
    for (const auto& acc : allAccounts_) {
        if (acc.username == username && acc.password == password) {
            return acc.id; 
        }
    }
    return ""; 
}

void AccountManager::saveCredentialsToFile() {
    const std::string filename = "data/accounts/accounts.txt";
    std::ofstream out(filename);

    if (!out) {
        QDebug(QtCriticalMsg) << "FATAL ERROR: Could not open account file for saving:" << QString::fromStdString(filename);
        return;
    }
    out << "ID;Username;Password;" << std::endl;
    for (const auto& acc : AccountManager::allAccounts_) {
        out << acc.id << ";" << acc.username << ";" << acc.password << ";" << std::endl;
    }
    out.close();
}

void AccountManager::updatePassword(const std::string& id, const std::string& newPass) {

    bool found = false;

    for (Account& acc : allAccounts_) {
        if (acc.id == id) {
            acc.password = newPass;
            found = true;
            QDebug(QtDebugMsg) << "Password updated in memory";
            break; 
        }
    }

    if (found) {
        saveCredentialsToFile();
        QDebug(QtDebugMsg) << "Credentials file saved successfully.";
    }
    else {
        QDebug(QtWarningMsg) << "FATAL: Account not found in memory during update. File accounts.txt not updated.";
    }
}