#ifndef ADDHOSPITALDIALOG_H
#define ADDHOSPITALDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>

struct Hospital {
    std::string H_name;
    std::string location;
    int available_beds;
    float rating;
    std::string contact;
    std::string doctor_name;
    int price;
};

class AddHospitalDialog : public QDialog {
    Q_OBJECT

public:
    AddHospitalDialog(QWidget *parent = nullptr);
    Hospital getHospital() const;

private:
    void setupUI();

    QLineEdit *nameInput;
    QLineEdit *locationInput;
    QSpinBox *bedsInput;
    QDoubleSpinBox *ratingInput;
    QLineEdit *contactInput;
    QLineEdit *doctorInput;
    QSpinBox *priceInput;
    QPushButton *okBtn;
    QPushButton *cancelBtn;
};

#endif // ADDHOSPITALDIALOG_H
