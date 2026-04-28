#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <vector>
#include <string>

// Hospital structure
struct Hospital {
    std::string H_name;
    std::string location;
    int available_beds;
    float rating;
    std::string contact;
    std::string doctor_name;
    int price;
};

// Patient structure
struct Patient {
    std::string P_name;
    int P_id;
    std::string contact;
    int price;
    std::string alloted_hospital;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddHospital();
    void onAddPatient();
    void onViewHospitals();
    void onViewPatients();
    void onSortByName();
    void onSortByRating();
    void onSortByBeds();
    void onSortByPrice();
    void onSearchByCity();
    void onClearSearch();
    void onSaveData();
    void onLoadData();

private:
    void setupUI();
    void refreshHospitalTable(const std::vector<Hospital>& hospitals);
    void refreshPatientTable();
    void loadHospitalsFromFile(const std::string& filename);
    void saveHospitalsToFile(const std::string& filename);

    // UI Components
    QWidget *centralWidget;
    QTableWidget *hospitalsTable;
    QTableWidget *patientsTable;
    QPushButton *addHospitalBtn;
    QPushButton *addPatientBtn;
    QPushButton *viewHospitalsBtn;
    QPushButton *viewPatientsBtn;
    QPushButton *sortByNameBtn;
    QPushButton *sortByRatingBtn;
    QPushButton *sortByBedsBtn;
    QPushButton *sortByPriceBtn;
    QPushButton *searchCityBtn;
    QPushButton *clearSearchBtn;
    QLineEdit *searchCityInput;
    QComboBox *viewSelector;

    // Data
    std::vector<Hospital> hospitals;
    std::vector<Patient> patients;
    std::string hospitalDataFile;
};

#endif // MAINWINDOW_H
