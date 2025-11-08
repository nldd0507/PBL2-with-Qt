#pragma once

#include <QDialog>
#include <QString>
#include "ui_PublisherAddGameDialog.h"


class PublisherAddGameDialog : public QDialog
{
	Q_OBJECT

public:
	PublisherAddGameDialog(QWidget *parent = nullptr);
	~PublisherAddGameDialog();

	QString getName() const;
	QString getPrice() const;
	QString getDiscount() const;
	QString getGenre() const;
	QString getAgeRating() const;

private slots:
	void on_okButton_clicked();
	void on_cancelButton_clicked();

private:
	Ui::PublisherAddGameDialogClass ui;
};

