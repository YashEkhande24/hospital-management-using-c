#include "mainwindow.h"
#include "addhospitaldialog.h"
#include "addpatientdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QWidget>
#include <QMessageBox>
#include <QFileDialog>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <fstream>
#include <sstream>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), hospitalDataFile("hospital_data.txt") {
    setWindowTitle("Hospital Management System");
    setGeometry(100, 100, 1200, 600);

    // Load data on startup
    loadHospitalsFromFile(hospitalDataFile);

    setupUI();

    // Create File menu
    QMenu *fileMenu = menuBar()->addMenu("&File");
    QAction *saveAction = fileMenu->addAction("&Save");
    QAction *loadAction = fileMenu->addAction("&Load");
    QAction *exitAction = fileMenu->addAction("E&xit");

    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveData);
    connect(loadAction, &QAction::triggered, this, &MainWindow::onLoadData);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    // Create Help menu
    QMenu *helpMenu = menuBar()->addMenu("&Help");
    QAction *aboutAction = helpMenu->addAction("&About");
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::information(this, "About", "Hospital Management System v1.0\n\n"
                                "A modern GUI application for managing hospitals and patients.");
    });
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Title
    QLabel *titleLabel = new QLabel("Hospital Management System", this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(14);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);

    // Control buttons layout
    QHBoxLayout *controlLayout = new QHBoxLayout();

    addHospitalBtn = new QPushButton("Add Hospital", this);
    addPatientBtn = new QPushButton("Add Patient", this);
    viewHospitalsBtn = new QPushButton("View Hospitals", this);
    viewPatientsBtn = new QPushButton("View Patients", this);
    sortByNameBtn = new QPushButton("Sort by Name", this);
    sortByRatingBtn = new QPushButton("Sort by Rating", this);
    sortByBedsBtn = new QPushButton("Sort by Beds", this);
    sortByPriceBtn = new QPushButton("Sort by Price", this);

    controlLayout->addWidget(addHospitalBtn);
    controlLayout->addWidget(addPatientBtn);
    controlLayout->addWidget(viewHospitalsBtn);
    controlLayout->addWidget(viewPatientsBtn);
    controlLayout->addWidget(sortByNameBtn);
    controlLayout->addWidget(sortByRatingBtn);
    controlLayout->addWidget(sortByBedsBtn);
    controlLayout->addWidget(sortByPriceBtn);

    mainLayout->addLayout(controlLayout);

    // Search layout
    QHBoxLayout *searchLayout = new QHBoxLayout();
    QLabel *searchLabel = new QLabel("Search by City:", this);
    searchCityInput = new QLineEdit(this);
    searchCityBtn = new QPushButton("Search", this);
    clearSearchBtn = new QPushButton("Clear", this);

    searchLayout->addWidget(searchLabel);
    searchLayout->addWidget(searchCityInput);
    searchLayout->addWidget(searchCityBtn);
    searchLayout->addWidget(clearSearchBtn);
    searchLayout->addStretch();

    mainLayout->addLayout(searchLayout);

    // Tables layout
    QHBoxLayout *tablesLayout = new QHBoxLayout();

    // Hospitals table
    QVBoxLayout *hospitalsLayout = new QVBoxLayout();
    QLabel *hospitalsLabel = new QLabel("Hospitals:", this);
    hospitalsTable = new QTableWidget(this);
    hospitalsTable->setColumnCount(7);
    hospitalsTable->setHorizontalHeaderLabels({"Hospital Name", "Location", "Available Beds", "Rating", "Contact", "Doctor Name", "Price"});
    hospitalsTable->horizontalHeader()->setStretchLastSection(true);
    hospitalsLayout->addWidget(hospitalsLabel);
    hospitalsLayout->addWidget(hospitalsTable);
    tablesLayout->addLayout(hospitalsLayout);

    // Patients table
    QVBoxLayout *patientsLayout = new QVBoxLayout();
    QLabel *patientsLabel = new QLabel("Patients:", this);
    patientsTable = new QTableWidget(this);
    patientsTable->setColumnCount(5);
    patientsTable->setHorizontalHeaderLabels({"Patient Name", "ID", "Contact", "Alloted Hospital", "Cost"});
    patientsTable->horizontalHeader()->setStretchLastSection(true);
    patientsLayout->addWidget(patientsLabel);
    patientsLayout->addWidget(patientsTable);
    tablesLayout->addLayout(patientsLayout);

    mainLayout->addLayout(tablesLayout);

    // Connect signals
    connect(addHospitalBtn, &QPushButton::clicked, this, &MainWindow::onAddHospital);
    connect(addPatientBtn, &QPushButton::clicked, this, &MainWindow::onAddPatient);
    connect(viewHospitalsBtn, &QPushButton::clicked, this, &MainWindow::onViewHospitals);
    connect(viewPatientsBtn, &QPushButton::clicked, this, &MainWindow::onViewPatients);
    connect(sortByNameBtn, &QPushButton::clicked, this, &MainWindow::onSortByName);
    connect(sortByRatingBtn, &QPushButton::clicked, this, &MainWindow::onSortByRating);
    connect(sortByBedsBtn, &QPushButton::clicked, this, &MainWindow::onSortByBeds);
    connect(sortByPriceBtn, &QPushButton::clicked, this, &MainWindow::onSortByPrice);
    connect(searchCityBtn, &QPushButton::clicked, this, &MainWindow::onSearchByCity);
    connect(clearSearchBtn, &QPushButton::clicked, this, &MainWindow::onClearSearch);

    // Show hospitals table by default
    onViewHospitals();
}

void MainWindow::onAddHospital() {
    AddHospitalDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Hospital h = dialog.getHospital();
        hospitals.push_back(h);
        QMessageBox::information(this, "Success", "Hospital added successfully!");
        refreshHospitalTable(hospitals);
        saveHospitalsToFile(hospitalDataFile);
    }
}

void MainWindow::onAddPatient() {
    AddPatientDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Patient p = dialog.getPatient();
        patients.push_back(p);
        QMessageBox::information(this, "Success", "Patient added successfully!");
        refreshPatientTable();
    }
}

void MainWindow::onViewHospitals() {
    refreshHospitalTable(hospitals);
}

void MainWindow::onViewPatients() {
    refreshPatientTable();
}

void MainWindow::onSortByName() {
    std::sort(hospitals.begin(), hospitals.end(),
              [](const Hospital &a, const Hospital &b) { return a.H_name < b.H_name; });
    refreshHospitalTable(hospitals);
    QMessageBox::information(this, "Sorted", "Hospitals sorted by name!");
}

void MainWindow::onSortByRating() {
    std::sort(hospitals.begin(), hospitals.end(),
              [](const Hospital &a, const Hospital &b) { return a.rating > b.rating; });
    refreshHospitalTable(hospitals);
    QMessageBox::information(this, "Sorted", "Hospitals sorted by rating!");
}

void MainWindow::onSortByBeds() {
    std::sort(hospitals.begin(), hospitals.end(),
              [](const Hospital &a, const Hospital &b) { return a.available_beds > b.available_beds; });
    refreshHospitalTable(hospitals);
    QMessageBox::information(this, "Sorted", "Hospitals sorted by available beds!");
}

void MainWindow::onSortByPrice() {
    std::sort(hospitals.begin(), hospitals.end(),
              [](const Hospital &a, const Hospital &b) { return a.price < b.price; });
    refreshHospitalTable(hospitals);
    QMessageBox::information(this, "Sorted", "Hospitals sorted by price!");
}

void MainWindow::onSearchByCity() {
    QString city = searchCityInput->text();
    if (city.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter a city name!");
        return;
    }

    std::vector<Hospital> filteredHospitals;
    for (const auto &h : hospitals) {
        if (h.location == city.toStdString()) {
            filteredHospitals.push_back(h);
        }
    }

    if (filteredHospitals.empty()) {
        QMessageBox::information(this, "Search Result", "No hospitals found in " + city + "!");
        refreshHospitalTable(hospitals);
    } else {
        refreshHospitalTable(filteredHospitals);
    }
}

void MainWindow::onClearSearch() {
    searchCityInput->clear();
    refreshHospitalTable(hospitals);
}

void MainWindow::onSaveData() {
    saveHospitalsToFile(hospitalDataFile);
    QMessageBox::information(this, "Success", "Data saved successfully!");
}

void MainWindow::onLoadData() {
    loadHospitalsFromFile(hospitalDataFile);
    refreshHospitalTable(hospitals);
    QMessageBox::information(this, "Success", "Data loaded successfully!");
}

void MainWindow::refreshHospitalTable(const std::vector<Hospital> &hospitals) {
    hospitalsTable->setRowCount(0);
    for (size_t i = 0; i < hospitals.size(); i++) {
        int row = hospitalsTable->rowCount();
        hospitalsTable->insertRow(row);

        hospitalsTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(hospitals[i].H_name)));
        hospitalsTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(hospitals[i].location)));
        hospitalsTable->setItem(row, 2, new QTableWidgetItem(QString::number(hospitals[i].available_beds)));
        hospitalsTable->setItem(row, 3, new QTableWidgetItem(QString::number(hospitals[i].rating, 'f', 2)));
        hospitalsTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(hospitals[i].contact)));
        hospitalsTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(hospitals[i].doctor_name)));
        hospitalsTable->setItem(row, 6, new QTableWidgetItem(QString::number(hospitals[i].price)));
    }
}

void MainWindow::refreshPatientTable() {
    patientsTable->setRowCount(0);
    for (size_t i = 0; i < patients.size(); i++) {
        int row = patientsTable->rowCount();
        patientsTable->insertRow(row);

        patientsTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(patients[i].P_name)));
        patientsTable->setItem(row, 1, new QTableWidgetItem(QString::number(patients[i].P_id)));
        patientsTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(patients[i].contact)));
        patientsTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(patients[i].alloted_hospital)));
        patientsTable->setItem(row, 4, new QTableWidgetItem(QString::number(patients[i].price)));
    }
}

void MainWindow::loadHospitalsFromFile(const std::string &filename) {
    std::ifstream file(filename);
    if (!file) {
        return; // File doesn't exist yet
    }

    hospitals.clear();
    Hospital h;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;

        std::getline(ss, h.H_name, ',');
        std::getline(ss, h.location, ',');
        std::getline(ss, token, ',');
        h.available_beds = std::stoi(token);
        std::getline(ss, token, ',');
        h.rating = std::stof(token);
        std::getline(ss, h.contact, ',');
        std::getline(ss, h.doctor_name, ',');
        std::getline(ss, token, ',');
        h.price = std::stoi(token);

        hospitals.push_back(h);
    }

    file.close();
}

void MainWindow::saveHospitalsToFile(const std::string &filename) {
    std::ofstream file(filename);
    if (!file) {
        QMessageBox::warning(this, "Error", "Unable to save data to file!");
        return;
    }

    for (const auto &h : hospitals) {
        file << h.H_name << "," << h.location << "," << h.available_beds << ","
             << h.rating << "," << h.contact << "," << h.doctor_name << ","
             << h.price << "\n";
    }

    file.close();
}
