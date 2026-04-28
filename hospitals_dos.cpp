#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <cstdlib>

using namespace std;

// Hospital structure
struct Hospital {
    string H_name;
    string location;
    int available_beds;
    float rating;
    string contact;
    string doctor_name;
    int price;
};

// Patient structure
struct Patient {
    string P_name;
    int P_id;
    string contact;
    int price;
    string alloted_hospital;
};

// Global data
vector<Hospital> hospitals;
vector<Patient> patients;
const string hospitalDataFile = "hospital_data.txt";

// Clear screen
void ClearScreen() {
    system("cls");
}

// Draw a box
void DrawLine(int width, char ch = '=') {
    for (int i = 0; i < width; i++) cout << ch;
    cout << "\n";
}

// Function to print hospital data
void PrintHospitalData(vector<Hospital>& hosp_list) {
    ClearScreen();
    DrawLine(110, '=');
    cout << "HOSPITAL DATA\n";
    DrawLine(110, '=');
    
    cout << left << setw(20) << "Hospital"
         << setw(15) << "Location"
         << setw(12) << "Beds"
         << setw(8) << "Rating"
         << setw(20) << "Contact"
         << setw(15) << "Doctor"
         << setw(10) << "Price\n";
    
    DrawLine(110, '-');
    
    for (size_t i = 0; i < hosp_list.size(); i++) {
        cout << left << setw(20) << hosp_list[i].H_name.substr(0, 19)
             << setw(15) << hosp_list[i].location.substr(0, 14)
             << setw(12) << hosp_list[i].available_beds
             << setw(8) << fixed << setprecision(1) << hosp_list[i].rating
             << setw(20) << hosp_list[i].contact.substr(0, 19)
             << setw(15) << hosp_list[i].doctor_name.substr(0, 14)
             << setw(10) << hosp_list[i].price << "\n";
    }
    
    DrawLine(110, '=');
    cout << endl;
}

// Function to print patient data
void PrintPatientData(vector<Patient>& pat_list) {
    ClearScreen();
    DrawLine(100, '=');
    cout << "PATIENT DATA\n";
    DrawLine(100, '=');
    
    cout << left << setw(20) << "Patient Name"
         << setw(10) << "ID"
         << setw(20) << "Contact"
         << setw(25) << "Hospital"
         << setw(10) << "Cost\n";
    
    DrawLine(100, '-');
    
    for (size_t i = 0; i < pat_list.size(); i++) {
        cout << left << setw(20) << pat_list[i].P_name.substr(0, 19)
             << setw(10) << pat_list[i].P_id
             << setw(20) << pat_list[i].contact.substr(0, 19)
             << setw(25) << pat_list[i].alloted_hospital.substr(0, 24)
             << setw(10) << pat_list[i].price << "\n";
    }
    
    DrawLine(100, '=');
    cout << endl;
}

// Function to print hospitals by city
void PrintHospitalByCity(string city, vector<Hospital> hosp_list) {
    ClearScreen();
    DrawLine(110, '=');
    cout << "HOSPITALS IN " << city << "\n";
    DrawLine(110, '=');
    
    cout << left << setw(20) << "Hospital"
         << setw(15) << "Location"
         << setw(12) << "Beds"
         << setw(8) << "Rating"
         << setw(20) << "Contact"
         << setw(15) << "Doctor"
         << setw(10) << "Price\n";
    
    DrawLine(110, '-');
    
    int count = 0;
    for (size_t i = 0; i < hosp_list.size(); i++) {
        if (hosp_list[i].location == city) {
            cout << left << setw(20) << hosp_list[i].H_name.substr(0, 19)
                 << setw(15) << hosp_list[i].location.substr(0, 14)
                 << setw(12) << hosp_list[i].available_beds
                 << setw(8) << fixed << setprecision(1) << hosp_list[i].rating
                 << setw(20) << hosp_list[i].contact.substr(0, 19)
                 << setw(15) << hosp_list[i].doctor_name.substr(0, 14)
                 << setw(10) << hosp_list[i].price << "\n";
            count++;
        }
    }
    
    if (count == 0) {
        cout << "No hospitals found in " << city << "\n";
    }
    
    DrawLine(110, '=');
    cout << endl;
}

// Add hospital
void AddHospitalData() {
    ClearScreen();
    DrawLine(50, '=');
    cout << "ADD NEW HOSPITAL\n";
    DrawLine(50, '=');
    
    Hospital h;
    
    cout << "Hospital Name: ";
    cin >> h.H_name;
    
    cout << "Location: ";
    cin >> h.location;
    
    cout << "Available Beds: ";
    cin >> h.available_beds;
    
    cout << "Rating (0-5): ";
    cin >> h.rating;
    
    cout << "Contact: ";
    cin >> h.contact;
    
    cout << "Doctor Name: ";
    cin >> h.doctor_name;
    
    cout << "Price Per Bed: ";
    cin >> h.price;
    
    DrawLine(50, '=');
    
    hospitals.push_back(h);
    cout << "Hospital added successfully!\n";
}

// Add patient
void AddPatientData() {
    ClearScreen();
    DrawLine(50, '=');
    cout << "ADD NEW PATIENT\n";
    DrawLine(50, '=');
    
    Patient p;
    
    cout << "Patient Name: ";
    cin >> p.P_name;
    
    cout << "Patient ID: ";
    cin >> p.P_id;
    
    cout << "Contact: ";
    cin >> p.contact;
    
    cout << "Booking Cost: ";
    cin >> p.price;
    
    cout << "Alloted Hospital: ";
    cin >> p.alloted_hospital;
    
    DrawLine(50, '=');
    
    patients.push_back(p);
    cout << "Patient added successfully!\n";
}

// Load hospital data from file
void LoadHospitalDataFromFile(const string& filename) {
    ifstream file(filename);
    if (!file) {
        return;
    }
    
    Hospital h;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string token;
        
        getline(ss, h.H_name, ',');
        getline(ss, h.location, ',');
        getline(ss, token, ',');
        h.available_beds = stoi(token);
        getline(ss, token, ',');
        h.rating = stof(token);
        getline(ss, h.contact, ',');
        getline(ss, h.doctor_name, ',');
        getline(ss, token, ',');
        h.price = stoi(token);
        
        hospitals.push_back(h);
    }
    
    file.close();
}

// Save hospital data to file
void SaveHospitalDataToFile(const string& filename) {
    ofstream file(filename);
    if (!file) {
        cout << "Error: Unable to save data!\n";
        return;
    }
    
    for (const auto& h : hospitals) {
        file << h.H_name << "," << h.location << "," << h.available_beds << ","
             << h.rating << "," << h.contact << "," << h.doctor_name << ","
             << h.price << "\n";
    }
    
    file.close();
}

// Sort by name
void SortByName() {
    sort(hospitals.begin(), hospitals.end(),
         [](const Hospital& a, const Hospital& b) { return a.H_name < b.H_name; });
    PrintHospitalData(hospitals);
}

// Sort by rating
void SortByRating() {
    sort(hospitals.begin(), hospitals.end(),
         [](const Hospital& a, const Hospital& b) { return a.rating > b.rating; });
    PrintHospitalData(hospitals);
}

// Sort by beds
void SortByBeds() {
    sort(hospitals.begin(), hospitals.end(),
         [](const Hospital& a, const Hospital& b) { return a.available_beds > b.available_beds; });
    PrintHospitalData(hospitals);
}

// Sort by price
void SortByPrice() {
    sort(hospitals.begin(), hospitals.end(),
         [](const Hospital& a, const Hospital& b) { return a.price < b.price; });
    PrintHospitalData(hospitals);
}

// Main menu
int main() {
    LoadHospitalDataFromFile(hospitalDataFile);
    
    int choice;
    do {
        ClearScreen();
        DrawLine(50, '=');
        cout << "HOSPITAL MANAGEMENT SYSTEM\n";
        DrawLine(50, '=');
        
        cout << "1. Add Hospital Data\n";
        cout << "2. Add Patient Data\n";
        cout << "3. Print Hospital Data\n";
        cout << "4. Print Patient Data\n";
        cout << "5. Sort Hospitals by Name\n";
        cout << "6. Sort Hospitals by Rating\n";
        cout << "7. Sort Hospitals by Beds\n";
        cout << "8. Sort Hospitals by Price\n";
        cout << "9. Print Hospitals by City\n";
        cout << "0. Exit\n";
        DrawLine(50, '=');
        
        cout << "Enter your choice: ";
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }
        
        switch (choice) {
        case 1:
            AddHospitalData();
            break;
        case 2:
            AddPatientData();
            break;
        case 3:
            PrintHospitalData(hospitals);
            break;
        case 4:
            PrintPatientData(patients);
            break;
        case 5:
            SortByName();
            break;
        case 6:
            SortByRating();
            break;
        case 7:
            SortByBeds();
            break;
        case 8:
            SortByPrice();
            break;
        case 9: {
            ClearScreen();
            cout << "Enter city name: ";
            string city;
            cin >> city;
            PrintHospitalByCity(city, hospitals);
            break;
        }
        case 0:
            cout << "Saving data...\n";
            SaveHospitalDataToFile(hospitalDataFile);
            cout << "Exiting the system.\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
        
        if (choice != 0) {
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
        }
    } while (choice != 0);
    
    return 0;
}
