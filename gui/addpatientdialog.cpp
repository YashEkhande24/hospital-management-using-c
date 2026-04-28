#include "addpatientdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>

AddPatientDialog::AddPatientDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Add Patient");
    setGeometry(200, 200, 400, 350);
    setupUI();
}

void AddPatientDialog::setupUI() {
    QVBoxLayout *layout = new QVBoxLayout(this);

    // Patient Name
    QHBoxLayout *nameLayout = new QHBoxLayout();
    nameLayout->addWidget(new QLabel("Patient Name:"));
    nameInput = new QLineEdit();
    nameLayout->addWidget(nameInput);
    layout->addLayout(nameLayout);

    // Patient ID
    QHBoxLayout *idLayout = new QHBoxLayout();
    idLayout->addWidget(new QLabel("Patient ID:"));
    idInput = new QSpinBox();
    idInput->setMaximum(1000000);
    idLayout->addWidget(idInput);
    layout->addLayout(idLayout);

    // Contact
    QHBoxLayout *contactLayout = new QHBoxLayout();
    contactLayout->addWidget(new QLabel("Contact:"));
    contactInput = new QLineEdit();
    contactLayout->addWidget(contactInput);
    layout->addLayout(contactLayout);

    // Booking Cost
    QHBoxLayout *costLayout = new QHBoxLayout();
    costLayout->addWidget(new QLabel("Booking Cost:"));
    costInput = new QSpinBox();
    costInput->setMaximum(1000000);
    costLayout->addWidget(costInput);
    layout->addLayout(costLayout);

    // Alloted Hospital
    QHBoxLayout *hospitalLayout = new QHBoxLayout();
    hospitalLayout->addWidget(new QLabel("Alloted Hospital:"));
    hospitalInput = new QLineEdit();
    hospitalLayout->addWidget(hospitalInput);
    layout->addLayout(hospitalLayout);

    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    okBtn = new QPushButton("OK");
    cancelBtn = new QPushButton("Cancel");
    buttonLayout->addWidget(okBtn);
    buttonLayout->addWidget(cancelBtn);
    layout->addLayout(buttonLayout);

    // Connect signals
    connect(okBtn, &QPushButton::clicked, [this]() {
        if (nameInput->text().isEmpty() || contactInput->text().isEmpty()) {
            QMessageBox::warning(this, "Input Error", "Please fill in all required fields!");
            return;
        }
        accept();
    });
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

Patient AddPatientDialog::getPatient() const {
    Patient p;
    p.P_name = nameInput->text().toStdString();
    p.P_id = idInput->value();
    p.contact = contactInput->text().toStdString();
    p.price = costInput->value();
    p.alloted_hospital = hospitalInput->text().toStdString();
    return p;
}
