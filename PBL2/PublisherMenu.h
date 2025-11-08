#pragma once

#include <QMainWindow>
#include "ui_PublisherMenu.h"
#include "publisher.h"
#include "game.h"

class PublisherMenu : public QMainWindow
{
	Q_OBJECT

public:
	PublisherMenu(Publisher*pub, QWidget *parent = nullptr);
	~PublisherMenu();
private slots:
	void on_showGamesButton_clicked();
	void on_deleteGameButton_clicked();
	void on_confirmDeleteButton_clicked();
	void on_addGameButton_clicked();
	void on_editGameButton_clicked();
	void on_changePasswordButton_clicked();
	void on_returnButton_clicked();
	// TODO: Them chuc nang sort 
private:
	Ui::MainWindow ui;

	Publisher* currentPublisher;

	void setupGameTable();
	void loadGamesTable();
};

