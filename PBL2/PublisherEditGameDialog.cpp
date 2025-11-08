#include "PublisherEditGameDialog.h"
#include <QMessageBox>
#include <QDoubleValidator> 
#include <QIntValidator>   
PublisherEditGameDialog::PublisherEditGameDialog(Game* gameToEdit, QWidget *parent)
	: QDialog(parent), gameToEdit_(gameToEdit)
{
	ui.setupUi(this);
    setWindowTitle(QString("Editing: %1").arg(QString::fromStdString(gameToEdit_->getName())));

    ui.nameInput->setText(QString::fromStdString(gameToEdit_->getName()));
    ui.priceInput->setText(QString::number(gameToEdit_->getPrice(), 'f', 2));
    ui.discountInput->setText(QString::number(gameToEdit_->getDiscount()));
    ui.genreInput->setText(QString::fromStdString(gameToEdit_->getGenre()));
    ui.ageRatingInput->setText(QString::fromStdString(gameToEdit_->getAgeRating()));

    ui.priceInput->setValidator(new QDoubleValidator(0, 9999.99, 2, this));
    ui.discountInput->setValidator(new QIntValidator(0, 100, this));
}

PublisherEditGameDialog::~PublisherEditGameDialog()
{}

QString PublisherEditGameDialog::getName() const { return ui.nameInput->text(); }
QString PublisherEditGameDialog::getPrice() const { return ui.priceInput->text(); }
QString PublisherEditGameDialog::getDiscount() const { return ui.discountInput->text(); }
QString PublisherEditGameDialog::getGenre() const { return ui.genreInput->text(); }
QString PublisherEditGameDialog::getAgeRating() const { return ui.ageRatingInput->text(); }

void PublisherEditGameDialog::on_okButton_clicked()
{
    if (ui.nameInput->text().isEmpty() || ui.priceInput->text().isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Name and Price fields cannot be empty.");
        return; 
    }

    bool priceOk, discountOk;
    ui.priceInput->text().toDouble(&priceOk);
    ui.discountInput->text().toDouble(&discountOk);

    if (!priceOk || !discountOk) {
        QMessageBox::critical(this, "Value Error", "Invalid Price or Discount value.");
        return; 
    }

    accept();
}

void PublisherEditGameDialog::on_cancelButton_clicked()
{
    reject();
}