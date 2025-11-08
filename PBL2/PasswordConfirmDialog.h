#pragma once

#include <QDialog>
#include "ui_PasswordConfirmDialog.h"

class PasswordConfirmDialog : public QDialog
{
	Q_OBJECT

public:
	PasswordConfirmDialog(QWidget *parent = nullptr);
	~PasswordConfirmDialog();

	QString getPassword() const;

private slots:
	void on_okButton_clicked();
	void on_cancelButton_clicked();
private:
	Ui::PasswordConfirmDialogClass ui;
};

