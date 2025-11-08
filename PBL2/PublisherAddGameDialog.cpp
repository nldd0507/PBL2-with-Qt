#include "PublisherAddGameDialog.h"
#include <QIntValidator> 
#include <QDoubleValidator>
PublisherAddGameDialog::PublisherAddGameDialog(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	setWindowTitle("Add New Game");
	ui.priceInput->setValidator(new QDoubleValidator(0, 9999.99, 2, this));
	ui.discountInput->setValidator(new QIntValidator(0, 100, this));
}

QString PublisherAddGameDialog::getName() const { return ui.nameInput->text(); }
QString PublisherAddGameDialog::getPrice() const { return ui.priceInput->text(); }
QString PublisherAddGameDialog::getDiscount() const { return ui.discountInput->text(); }
QString PublisherAddGameDialog::getGenre() const { return ui.genreInput->text(); }
QString PublisherAddGameDialog::getAgeRating() const { return ui.ageRatingInput->text(); }

PublisherAddGameDialog::~PublisherAddGameDialog()
{}

void PublisherAddGameDialog::on_okButton_clicked() { accept(); }
void PublisherAddGameDialog::on_cancelButton_clicked() { reject(); }