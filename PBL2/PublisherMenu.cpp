#include "PublisherMenu.h"
#include "PasswordConfirmDialog.h"
#include "PublisherAddGameDialog.h"
#include "PublisherEditGameDialog.h"
#include "PublisherChangePasswordDialog.h"
#include "AccountManager.h"
#include "publisher.h"
#include "game.h"
#include "utils.h"

#include <QMessageBox>
#include <QTableWidgetItem>
#include <QString>
#include <QDebug> 
#include <QHeaderView>
#include <QDoubleValidator>
#include <QIntValidator>

PublisherMenu::PublisherMenu(Publisher* pub, QWidget *parent)
	: QMainWindow(parent), currentPublisher(pub)
{
	ui.setupUi(this);
    ui.gamesTable->hide();
    ui.confirmDeleteButton->hide();
	setWindowTitle(QString("Publisher Dashboard - Logged in as: %1").arg(QString::fromStdString(pub->getName())));

	setupGameTable();
	loadGamesTable();
}

PublisherMenu::~PublisherMenu()
{}

void PublisherMenu::setupGameTable() {
	QTableWidget* table = ui.gamesTable;
    table->setColumnCount(7);

    QStringList headers = { "ID", "Name", "Price ($)", "Discount (%)", "After Discount","Genre" ,"AgeRating" };
    table->setHorizontalHeaderLabels(headers);

    QHeaderView* header = table->horizontalHeader();
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    header->setSectionResizeMode(5, QHeaderView::Stretch);

    header->setSectionResizeMode(0, QHeaderView::ResizeToContents); 
    header->setSectionResizeMode(2, QHeaderView::ResizeToContents); 
    header->setSectionResizeMode(3, QHeaderView::ResizeToContents); 
    header->setSectionResizeMode(4, QHeaderView::ResizeToContents); 
    header->setSectionResizeMode(6, QHeaderView::ResizeToContents); 

    QFont font = header->font();
    font.setBold(true);
    header->setFont(font);


    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows); 
}

void PublisherMenu::loadGamesTable()
{
    QTableWidget* table = ui.gamesTable;
    table->setRowCount(0);

    const std::vector<Game*>& games = currentPublisher->getGames();
    table->setRowCount(games.size());

    for (int i = 0; i < games.size(); ++i) {
        Game* g = games[i];
        if (g) {
            QTableWidgetItem* idItem = new QTableWidgetItem(QString::fromStdString(g->getId()));
            QTableWidgetItem* nameItem = new QTableWidgetItem(QString::fromStdString(g->getName()));
            QTableWidgetItem* priceItem = new QTableWidgetItem(QString::number(g->getPrice(), 'f', 2));
            QTableWidgetItem* discountItem = new QTableWidgetItem(QString::number(g->getDiscount()));
            QTableWidgetItem* afterDiscountItem = new QTableWidgetItem(QString::number(g->getAfterDiscount(), 'f', 2));
            QTableWidgetItem* ageItem = new QTableWidgetItem(QString::fromStdString(g->getAgeRating()));
            QTableWidgetItem* genreItem = new QTableWidgetItem(QString::fromStdString(g->getGenre()));

            idItem->setTextAlignment(Qt::AlignCenter);
            discountItem->setTextAlignment(Qt::AlignCenter);
            ageItem->setTextAlignment(Qt::AlignCenter);
            priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            afterDiscountItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

            table->setItem(i, 0, idItem);
            table->setItem(i, 1, nameItem);
            table->setItem(i, 2, priceItem);
            table->setItem(i, 3, discountItem);
            table->setItem(i, 4, afterDiscountItem);
            table->setItem(i, 5, genreItem); 
            table->setItem(i, 6, ageItem);
        }
    }
}

void PublisherMenu::on_showGamesButton_clicked()
{
    if (ui.gamesTable->isVisible()) {
        ui.gamesTable->hide();
        ui.statusBar->showMessage("Game list hidden.", 2000);
    }
    else {
        loadGamesTable();
        ui.gamesTable->show();
        ui.statusBar->showMessage("Game list displayed.", 2000);
    }

    ui.confirmDeleteButton->hide();
}

void PublisherMenu::on_deleteGameButton_clicked() {

    if (ui.confirmDeleteButton->isVisible()) {
        ui.gamesTable->hide();
        ui.confirmDeleteButton->hide();
        ui.statusBar->showMessage("Delete mode canceled", 2000);
        
    }
    else {
        loadGamesTable();
        ui.gamesTable->show();
        ui.confirmDeleteButton->show();
        ui.statusBar->showMessage("Select a game to delete, then click 'Confirm Delete'.", 4000);
    }
}
void PublisherMenu::on_confirmDeleteButton_clicked() {
    QTableWidget* table = ui.gamesTable;
    QModelIndexList selectedRows = table->selectionModel()->selectedRows();

    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "Deletion Error", "Please select a Game to delete.");
        return;
    }

    int row = selectedRows.constFirst().row();
    QString q_id = table->item(row, 0)->text();
    std::string gameId = q_id.toStdString();
    QString q_name = table->item(row, 1)->text();

    PasswordConfirmDialog passDialog(this);
    if (passDialog.exec() == QDialog::Accepted)
    {
        QString inputPass = passDialog.getPassword();

        if (currentPublisher->confirmPassword(inputPass.toStdString()))
        {
            QMessageBox::StandardButton finalConfirm;
            finalConfirm = QMessageBox::question(this, "Confirm Deletion",
                QString("Are you absolutely sure you want to delete '%1' (%2)?\nThis action cannot be undone.")
                .arg(q_name)
                .arg(q_id),
                QMessageBox::Yes | QMessageBox::No);

            if (finalConfirm == QMessageBox::Yes)
            {
                currentPublisher->deleteGame(gameId);
                table->removeRow(row);
                Game::saveAllGamesSummary();
                currentPublisher->savePublisherDetail();
                ui.statusBar->showMessage("Game ID " + q_id + " deleted successfully. Password confirmed.", 4000);
                ui.confirmDeleteButton->hide();
            }
        }
        else
        {
            QMessageBox::critical(this, "Confirmation Error", "Incorrect password. Deletion failed.");
        }
    }
    
}

void PublisherMenu::on_addGameButton_clicked() {
    PublisherAddGameDialog addDialog(this);

    if (addDialog.exec() == QDialog::Accepted) {
        QString q_name = addDialog.getName();
        QString q_price = addDialog.getPrice();
        QString q_discount = addDialog.getDiscount();
        QString q_genre = addDialog.getGenre();
        QString q_ageRating = addDialog.getAgeRating();
        if (q_name.isEmpty() || q_price.isEmpty()) {
            QMessageBox::warning(this, "Input Error", "Game Name and Price cannot be empty.");
            return;
        }

        bool priceOk, discountOk;
        double price = q_price.toDouble(&priceOk);
        double discount = q_discount.toDouble(&discountOk);
        if (!priceOk || !discountOk || discount > 100.0) {
            QMessageBox::critical(this, "Value Error", "Invalid Price or Discount value.");
            return;
        }

        std::string id = utils::getNewGameId(*currentPublisher);

        Game* newGame = new Game(
            id,
            q_name.toStdString(),
            price,
            discount,
            q_genre.toStdString(),
            q_ageRating.toStdString(),
            currentPublisher);
        currentPublisher->addGame(newGame);
        loadGamesTable();
        ui.statusBar->showMessage(QString("Game '%1' added successfully.").arg(q_name), 4000);
    }
}
void PublisherMenu::on_editGameButton_clicked() {
    QModelIndexList selectedRows = ui.gamesTable->selectionModel()->selectedRows();
    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "Edit Error", "Please select a game from the table to edit.");
        return;
    }
    if (!ui.gamesTable->isVisible()) {
        loadGamesTable();
        ui.gamesTable->show();
        ui.statusBar->showMessage("Game list loaded. Please select game again to edit.", 3000);
        return;
    }
    int row = selectedRows.first().row();
    std::string gameId = ui.gamesTable->item(row, 0)->text().toStdString();
    Game* gameToEdit = nullptr;
    for (Game* g : currentPublisher->getGames()) {
        if (g->getId() == gameId) {
            gameToEdit = g;
            break;
        }
    }

    if (!gameToEdit) {
        QMessageBox::critical(this, "Edit Error", "Could not find the selected game in memory.");
        return;
    }

    PasswordConfirmDialog passDialog(this);
    if (passDialog.exec() == QDialog::Accepted)
    {
        QString inputPass = passDialog.getPassword();
        if (currentPublisher->confirmPassword(inputPass.toStdString()))
        {
            PublisherEditGameDialog editDialog(gameToEdit, this);

            if (editDialog.exec() == QDialog::Accepted)
            {
                QMessageBox::StandardButton finalConfirm;
                finalConfirm = QMessageBox::question(this, "Confirm Edit",
                    "Are you sure you want to save these changes?",
                    QMessageBox::Yes | QMessageBox::No);

                if (finalConfirm == QMessageBox::Yes)
                {
                    QString newName = editDialog.getName();
                    QString newPriceStr = editDialog.getPrice();
                    QString newDiscountStr = editDialog.getDiscount();
                    QString newGenre = editDialog.getGenre();
                    QString newAgeRating = editDialog.getAgeRating();

                    gameToEdit->setName(newName.toStdString());
                    gameToEdit->setPrice(newPriceStr.toDouble());
                    gameToEdit->setDiscount(newDiscountStr.toDouble());
                    gameToEdit->setGenre(newGenre.toStdString());
                    gameToEdit->setAgeRating(newAgeRating.toStdString());

                    gameToEdit->saveGameDetail();
                    Game::saveAllGamesSummary();

                    loadGamesTable();
                    ui.statusBar->showMessage(QString("Successfully edited '%1'").arg(newName), 4000);
                }
            }
        }
        else
        {
            QMessageBox::critical(this, "Confirmation Error", "Incorrect password. Edit failed.");
        }
    }
}
void PublisherMenu::on_changePasswordButton_clicked() {
    PublisherChangePasswordDialog passDialog(this);

    if (passDialog.exec() == QDialog::Accepted)
    {
        QString q_oldPass = passDialog.getOldPassword();
        QString q_newPass = passDialog.getNewPassword();

        std::string oldPass = q_oldPass.toStdString();
        std::string newPass = q_newPass.toStdString();

        if (currentPublisher->confirmPassword(oldPass))
        {

            currentPublisher->setPassword(newPass);

            currentPublisher->savePublisherDetail();

            AccountManager::updatePassword(currentPublisher->getId(), newPass);

            QMessageBox::information(this, "Success", "Password updated successfully!");
            ui.statusBar->showMessage("Password changed.", 3000);
        }
        else
        {
            // Mật khẩu cũ không đúng
            QMessageBox::critical(this, "Error", "The old password entered is incorrect. Change failed.");
        }
    }
    // Ngược lại, người dùng nhấn Cancel, không làm gì cả.
}
void PublisherMenu::on_returnButton_clicked()
{
    if (QWidget* parent = this->parentWidget()) {
        parent->show();
    }
    this->close();
}