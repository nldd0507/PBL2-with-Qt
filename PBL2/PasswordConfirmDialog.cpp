#include "PasswordConfirmDialog.h"

PasswordConfirmDialog::PasswordConfirmDialog(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);

	ui.passwordInput->setEchoMode(QLineEdit::Password);
}

PasswordConfirmDialog::~PasswordConfirmDialog()
{}

QString PasswordConfirmDialog::getPassword() const {
	return ui.passwordInput->text();
}

void PasswordConfirmDialog::on_okButton_clicked(){
	accept();
}
void PasswordConfirmDialog::on_cancelButton_clicked(){

	reject();
}