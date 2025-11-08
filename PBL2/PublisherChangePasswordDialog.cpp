#include "PublisherChangePasswordDialog.h"
#include <QMessageBox>

PublisherChangePasswordDialog::PublisherChangePasswordDialog(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);

    setWindowTitle("Change Password");

    ui.oldPassInput->setEchoMode(QLineEdit::Password);
    ui.newPassInput->setEchoMode(QLineEdit::Password);
    ui.confirmPassInput->setEchoMode(QLineEdit::Password);
}

PublisherChangePasswordDialog::~PublisherChangePasswordDialog()
{}

QString PublisherChangePasswordDialog::getOldPassword() const {
    return ui.oldPassInput->text();
}
QString PublisherChangePasswordDialog::getNewPassword() const {
    return ui.newPassInput->text();
}
QString PublisherChangePasswordDialog::getConfirmPassword() const {
    return ui.confirmPassInput->text();
}

void PublisherChangePasswordDialog::on_okButton_clicked()
{
    QString oldPass = getOldPassword();
    QString newPass = getNewPassword();
    QString confirmPass = getConfirmPassword();

    if (newPass.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "New password cannot be empty.");
        ui.newPassInput->setFocus();
        return;
    }


    if (newPass != confirmPass) {
        QMessageBox::warning(this, "Input Error", "New passwords do not match.");
        ui.confirmPassInput->clear();
        ui.confirmPassInput->setFocus();
        return; 
    }

    accept();
}

void PublisherChangePasswordDialog::on_cancelButton_clicked()
{
    reject();
}