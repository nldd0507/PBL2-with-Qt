#include "PBL2.h"
#include "PublisherMenu.h"
#include "AccountManager.h"
#include "publisher.h"
#include <qmessagebox.h>
#include <qstring.h>

//using namespace std;
PBL2::PBL2(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    loadInitialData();
    ui.statusLabel->setText("");
}

PBL2::~PBL2()
{}

void PBL2::loadInitialData() {
    AccountManager::loadAccounts();
    ui.statusBar->showMessage("Data load succesfully.", 3000);
}
void PBL2::on_loginButton_clicked() {
    QString q_username = ui.usernameInput->text();
    QString q_password = ui.passwordInput->text();
    std::string username = q_username.toStdString();
    std::string password = q_password.toStdString();

    std::string accountId = AccountManager::checkLogin(username, password);

    if (accountId.empty()) {
        ui.statusLabel->setText("Invalid Username or Password.");
        ui.passwordInput->clear();
        ui.usernameInput->setFocus();
        return;
    }
    Publisher* loggedInPublisher = nullptr; 
    if (accountId.rfind("P", 0) == 0) {
        ui.statusLabel->setText("Login successful. Loading publisher data...");
        loggedInPublisher = Publisher::loadDetailsFromId(accountId, username, password);
    }
    // else if (accountId.rfind("U", 0) == 0) {
    //    // TODO: Tai User
    // }
    if (loggedInPublisher) {
        this->hide();
        PublisherMenu* pubMenu = new PublisherMenu(loggedInPublisher, this);
        pubMenu->show();
    }
    else {
        ui.statusLabel->setText("Error: Login valid, but failed to load publisher data.");
    }
}

