#pragma once

#include <QDialog>
#include "ui_PublisherEditGameDialog.h"
#include "Game.h"

class PublisherEditGameDialog : public QDialog
{
	Q_OBJECT

public:
	PublisherEditGameDialog(Game* gameToEdit, QWidget *parent = nullptr);
	~PublisherEditGameDialog();


	QString getName() const;
	QString getPrice() const;
	QString getDiscount() const;
	QString getGenre() const;
	QString getAgeRating() const;
private slots:
	void on_okButton_clicked();
	void on_cancelButton_clicked();
private:
	Ui::PublisherEditGameDialogClass ui;
	Game* gameToEdit_;
};

