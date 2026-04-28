#ifndef ADDPATIENTDIALOG_H
#define ADDPATIENTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>

struct Patient {
    std::string P_name;
    int P_id;
    std::string contact;
    int price;
    std::string alloted_hospital;
};

class AddPatientDialog : public QDialog {
    Q_OBJECT

public:
    AddPatientDialog(QWidget *parent = nullptr);
    Patient getPatient() const;

private:
    void setupUI();

    QLineEdit *nameInput;
    QSpinBox *idInput;
    QLineEdit *contactInput;
    QSpinBox *costInput;
    QLineEdit *hospitalInput;
    QPushButton *okBtn;
    QPushButton *cancelBtn;
};

#endif // ADDPATIENTDIALOG_H
