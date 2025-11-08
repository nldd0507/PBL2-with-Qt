#pragma once

#include <QDialog>
#include "ui_PublisherChangePasswordDialog.h"

class PublisherChangePasswordDialog : public QDialog
{
	Q_OBJECT

public:
	PublisherChangePasswordDialog(QWidget *parent = nullptr);
	~PublisherChangePasswordDialog();

	QString getOldPassword() const;
	QString getNewPassword() const;
	QString getConfirmPassword() const;
private slots:

	void on_okButton_clicked();
	void on_cancelButton_clicked();

private:
	Ui::PublisherChangePasswordDialogClass ui;
};

