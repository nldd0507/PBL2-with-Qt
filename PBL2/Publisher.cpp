#include "utils.h"
#include "publisher.h"
#include "game.h"

#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <filesystem> 
#include <exception>

// STATIC INIT
std::vector<Publisher*> Publisher::allPublishers_;

Publisher::Publisher(const std::string& id, const std::string& username, const std::string& pw, const std::string& sN, const std::string& n )
    : UserBase(id, username, pw), sortName_(sN), name_(n){
    //this->savePublisherDetail();
    allPublishers_.push_back(this);
    //Publisher(id, username, password, sortName_from_file, name_from_file);
}

Publisher::~Publisher() {
    for (auto* g : gameList_)
        if (g) {
            delete g;
        }
    gameList_.clear();
    allPublishers_.erase(std::remove(allPublishers_.begin(), allPublishers_.end(), this), allPublishers_.end());
}


void Publisher::addGame(Game* g) {
    if (g){
        gameList_.push_back(g);
        this->savePublisherDetail();
    }
}

void Publisher::deleteGame(const std::string& gameId) {
    if (gameList_.empty()) {
        return;
    }

    auto it = std::find_if(gameList_.begin(), gameList_.end(),
        [&gameId](Game* g) { return g->getId() == gameId; });

    if (it == gameList_.end()) {  
        return;
    }

    Game* g = *it;
    gameList_.erase(it);
    delete g;
    Game::saveAllGamesSummary();
    //TODO : Them xoa file detail
    this->savePublisherDetail();
}

bool Publisher::confirmPassword(const std::string& inputPass) const { 
    return inputPass == password_; 
}

std::ostream& operator<<(std::ostream& o, const Publisher& p) {
    o << "Publisher ID: " << p.id_
        << " | Name: " << p.name_
        << " | Sort Name: " << p.sortName_
        << " | Total Games: " << p.gameList_.size();
    return o;
}


// STATIC METHOD


Publisher* Publisher::getPublisherById(const std::string& id) {
    for (auto* p : allPublishers_) {
        if (p && p->id_ == id) {
            return p;
        }
    }
    return nullptr;
}

void Publisher::addPublisher(Publisher* p) {
    if (p) allPublishers_.push_back(p);
}

void Publisher::saveAllPublishersSummary(const std::string& filename) {
    std::string path = "data/publishers/" + filename;
    std::ofstream out(path);
    if (!out) {
        std::cerr << "Cannot open file: " << filename << std::endl;
        return;
    }
    out << "ID;Short Name;Name;Password"<<std::endl;
    for (auto* p : allPublishers_) {
        if (p) {
            out << p->id_ << ";" << p->sortName_ << ";" << p->name_ <<";" << p->password_<<";" << std::endl;
        }
    }

    out.close();
    //std::cout << "Data exported to " << filename << std::endl;
}

void Publisher::savePublisherDetail() const {
    std::string path = "data/publishers/" + id_ + ".txt";
    std::ofstream fout(path);
    if (!fout.is_open()) {
        std::cerr << "Error: cannot write publisher file: " << path << "\n";
        return;
    }

    fout << "id:" << id_ << "\n";
    fout << "sortName:" << sortName_ << "\n";
    fout << "name:" << name_ << "\n";
    fout << "games:";   
    for (auto* game : gameList_) {
        fout << game->getId()<<";";
    }
    fout << "\n";
    fout.close(); 
    saveAllPublishersSummary();
}


Publisher* Publisher::loadDetailsFromId(const std::string& id, const std::string& username, const std::string& password)
{
    std::string path = "data/publishers/" + id + ".txt";
    std::ifstream fin(path);
    if (!fin.is_open()) {
        std::cerr << "Error: Cannot open publisher detail file: " << path << std::endl;
        return nullptr;
    }

    std::string sortName_from_file;
    std::string name_from_file;
    std::vector<std::string> gameIds_from_file;
    std::string line;

    try {
        std::getline(fin, line);

        std::getline(fin, line);
        sortName_from_file = line.substr(9); 

 
        std::getline(fin, line);
        name_from_file = line.substr(5);

        std::getline(fin, line);
        std::string gameIdListString = line.substr(6); 

        //tach chuoi
        std::stringstream ss(gameIdListString);
        std::string gameId;
        while (std::getline(ss, gameId, ';')) {
            if (!gameId.empty()) {
                gameIds_from_file.push_back(gameId);
            }
        }

    }
    catch (const std::exception& e) {
        std::cerr << "Error parsing fixed-format publisher file " << path << ": " << e.what() << std::endl;
        fin.close();
        return nullptr;
    }

    fin.close();

    Publisher* newPub = new Publisher(id, username, password, sortName_from_file, name_from_file);

    for (const std::string& gameId : gameIds_from_file) {
        Game* loadedGame = Game::loadDetailsFromId(gameId, newPub);
        if (loadedGame) {
           
            newPub->gameList_.push_back(loadedGame);
        }
    }

    return newPub;
}


Publisher* Publisher::checkPublisherExist(const std::string &id, const std::string &pw) {
    for (auto* p : allPublishers_) {
        if ((p!=nullptr) && (p->id_ == id) &&(p->password_ == pw)) return p;
    }
    return nullptr;
}