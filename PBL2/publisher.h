#ifndef publisher_h 
#define publisher_h

#include "UserBase.h"
#include <vector>
#include <string>
#include <memory>
#include <fstream>
#include <iostream>
//using namespace std; 

class Game;
class Publisher: public UserBase {
public:
	Publisher(const std::string& id, const std::string& username, const std::string& pw, const std::string& sN, const std::string& n);
	//Publisher(const std::string& id, const std::string& pw);
	~Publisher();

	//getter
	std::string getName() const { return name_; }
	std::string getSortName() const { return sortName_; }
	const std::vector<Game*>& getGames() const { return gameList_; }
	size_t getSizeGameList() const { return gameList_.size(); };
	//void showAllGames();s

	void addGame(Game *g);
	//void editGame();
	void deleteGame(const std::string& gameId);
	bool confirmPassword(const std::string &inputPass) const;

	friend std::ostream& operator << (std::ostream& o, const Publisher& p);
	void savePublisherDetail() const;

	static void addPublisher(Publisher* p);
	static Publisher* getPublisherById(const std::string& id);
	static Publisher* checkPublisherExist(const std::string& id, const std::string& pw);
	static void saveAllPublishersSummary(const std::string& file = "publishers.txt");
	static Publisher* loadDetailsFromId(const std::string& id, const std::string& username, const std::string& password);
	
private:
	std::string sortName_;
	std::string name_;
	std::vector<Game*> gameList_;

	static std::vector<Publisher*> allPublishers_;
};



#endif