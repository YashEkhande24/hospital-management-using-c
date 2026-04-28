#include "addhospitaldialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>

AddHospitalDialog::AddHospitalDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Add Hospital");
    setGeometry(200, 200, 400, 400);
    setupUI();
}

void AddHospitalDialog::setupUI() {
    QVBoxLayout *layout = new QVBoxLayout(this);

    // Hospital Name
    QHBoxLayout *nameLayout = new QHBoxLayout();
    nameLayout->addWidget(new QLabel("Hospital Name:"));
    nameInput = new QLineEdit();
    nameLayout->addWidget(nameInput);
    layout->addLayout(nameLayout);

    // Location
    QHBoxLayout *locationLayout = new QHBoxLayout();
    locationLayout->addWidget(new QLabel("Location:"));
    locationInput = new QLineEdit();
    locationLayout->addWidget(locationInput);
    layout->addLayout(locationLayout);

    // Available Beds
    QHBoxLayout *bedsLayout = new QHBoxLayout();
    bedsLayout->addWidget(new QLabel("Available Beds:"));
    bedsInput = new QSpinBox();
    bedsInput->setMaximum(10000);
    bedsLayout->addWidget(bedsInput);
    layout->addLayout(bedsLayout);

    // Rating
    QHBoxLayout *ratingLayout = new QHBoxLayout();
    ratingLayout->addWidget(new QLabel("Rating:"));
    ratingInput = new QDoubleSpinBox();
    ratingInput->setMinimum(0.0);
    ratingInput->setMaximum(5.0);
    ratingInput->setSingleStep(0.1);
    ratingLayout->addWidget(ratingInput);
    layout->addLayout(ratingLayout);

    // Contact
    QHBoxLayout *contactLayout = new QHBoxLayout();
    contactLayout->addWidget(new QLabel("Contact:"));
    contactInput = new QLineEdit();
    contactLayout->addWidget(contactInput);
    layout->addLayout(contactLayout);

    // Doctor Name
    QHBoxLayout *doctorLayout = new QHBoxLayout();
    doctorLayout->addWidget(new QLabel("Doctor Name:"));
    doctorInput = new QLineEdit();
    doctorLayout->addWidget(doctorInput);
    layout->addLayout(doctorLayout);

    // Price
    QHBoxLayout *priceLayout = new QHBoxLayout();
    priceLayout->addWidget(new QLabel("Price Per Bed:"));
    priceInput = new QSpinBox();
    priceInput->setMaximum(1000000);
    priceLayout->addWidget(priceInput);
    layout->addLayout(priceLayout);

    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    okBtn = new QPushButton("OK");
    cancelBtn = new QPushButton("Cancel");
    buttonLayout->addWidget(okBtn);
    buttonLayout->addWidget(cancelBtn);
    layout->addLayout(buttonLayout);

    // Connect signals
    connect(okBtn, &QPushButton::clicked, [this]() {
        if (nameInput->text().isEmpty() || locationInput->text().isEmpty() ||
            contactInput->text().isEmpty() || doctorInput->text().isEmpty()) {
            QMessageBox::warning(this, "Input Error", "Please fill in all fields!");
            return;
        }
        accept();
    });
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

Hospital AddHospitalDialog::getHospital() const {
    Hospital h;
    h.H_name = nameInput->text().toStdString();
    h.location = locationInput->text().toStdString();
    h.available_beds = bedsInput->value();
    h.rating = static_cast<float>(ratingInput->value());
    h.contact = contactInput->text().toStdString();
    h.doctor_name = doctorInput->text().toStdString();
    h.price = priceInput->value();
    return h;
}
