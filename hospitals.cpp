// C++ program to implement the Hospital 
// Management System 
// DOS-style GUI enhancements
#include <bits/stdc++.h>
#include <windows.h>
// Set console text color
void SetColor(int color) {
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Draw a horizontal line
void DrawHLine(int width, char ch = 205) {
	for (int i = 0; i < width; ++i) std::cout << ch;
	std::cout << "\n";
}

// Draw a DOS-style box with a title
void DrawBox(const std::string& title, int width = 41) {
	std::cout << (char)201; // top-left corner
	for (int i = 0; i < width - 2; ++i) std::cout << (char)205; // top border
	std::cout << (char)187 << "\n"; // top-right corner
	std::cout << (char)186;
	int pad = (width - 2 - title.size()) / 2;
	for (int i = 0; i < pad; ++i) std::cout << ' ';
	std::cout << title;
	for (int i = 0; i < width - 2 - pad - title.size(); ++i) std::cout << ' ';
	std::cout << (char)186 << "\n";
	std::cout << (char)204;
	for (int i = 0; i < width - 2; ++i) std::cout << (char)205;
	std::cout << (char)185 << "\n";
}

// Clear screen (Windows)
void ClearScreen() {
	system("cls");
}
using namespace std;

// Store the data of Hospital
class Hospital {
public:
	string H_name;
	string location;
	int available_beds;
	float rating;
	string contact;
	string doctor_name;
	int price;
};

// Stores the data of Patient
class Patient : public Hospital {
public:
	string P_name;
	int P_id;
};

// Function to print hospital data
void PrintHospitalData(vector<Hospital>& hospitals) {
	ClearScreen();
	SetColor(11); // Cyan
	DrawBox(" HOSPITAL DATA ", 90);
	SetColor(14); // Yellow
	cout << left << setw(20) << "Hospital Name"
		 << setw(15) << "Location"
		 << setw(15) << "Beds Available"
		 << setw(10) << "Rating"
		 << setw(20) << "Contact"
		 << setw(15) << "Doctor Name"
		 << setw(10) << "Price\n";
	SetColor(8); // Gray
	DrawHLine(90, 196);
	SetColor(7); // Default
	for (size_t i = 0; i < hospitals.size(); i++) {
		cout << left << setw(20) << hospitals[i].H_name
			 << setw(15) << hospitals[i].location
			 << setw(15) << hospitals[i].available_beds
			 << setw(10) << hospitals[i].rating
			 << setw(20) << hospitals[i].contact
			 << setw(15) << hospitals[i].doctor_name
			 << setw(10) << hospitals[i].price << "\n";
	}
	SetColor(11);
	DrawHLine(90, 205);
	SetColor(7);
	cout << endl;
}

// Function to print patient data
void PrintPatientData(vector<Patient>& patients, vector<Hospital>& hospitals) {
	ClearScreen();
	SetColor(13); // Magenta
	DrawBox(" PATIENT DATA ", 80);
	SetColor(14);
	cout << left << setw(20) << "Patient Name"
		 << setw(10) << "ID"
		 << setw(20) << "Contact"
		 << setw(20) << "Alloted Hospital"
		 << setw(10) << "Cost\n";
	SetColor(8);
	DrawHLine(80, 196);
	SetColor(7);
	for (size_t i = 0; i < patients.size(); i++) {
		cout << left << setw(20) << patients[i].P_name
			 << setw(10) << patients[i].P_id
			 << setw(20) << patients[i].contact
			 << setw(20) << (i < hospitals.size() ? hospitals[i].H_name : "N/A")
			 << setw(10) << patients[i].price << "\n";
	}
	SetColor(13);
	DrawHLine(80, 205);
	SetColor(7);
	cout << endl;
}

// Function to print hospitals by city
void PrintHospitalBycity(string city, vector<Hospital> hospitals) {
	ClearScreen();
	SetColor(10); // Green
	std::string title = " HOSPITALS IN " + city + " ";
	DrawBox(title, 90);
	SetColor(14);
	cout << left << setw(20) << "Hospital Name"
		 << setw(15) << "Location"
		 << setw(15) << "Beds Available"
		 << setw(10) << "Rating"
		 << setw(20) << "Contact"
		 << setw(15) << "Doctor Name"
		 << setw(10) << "Price\n";
	SetColor(8);
	DrawHLine(90, 196);
	SetColor(7);
	for (size_t i = 0; i < hospitals.size(); i++) {
		if (hospitals[i].location != city)
			continue;
		cout << left << setw(20) << hospitals[i].H_name
			 << setw(15) << hospitals[i].location
			 << setw(15) << hospitals[i].available_beds
			 << setw(10) << hospitals[i].rating
			 << setw(20) << hospitals[i].contact
			 << setw(15) << hospitals[i].doctor_name
			 << setw(10) << hospitals[i].price << "\n";
	}
	SetColor(10);
	DrawHLine(90, 205);
	SetColor(7);
	cout << endl;
}

// Comparator function to sort by name
bool name(Hospital& A, Hospital& B) {
	return A.H_name > B.H_name;
}

// Function to sort hospitals by name
void SortHospitalByName(vector<Hospital> hospitals) {
	sort(hospitals.begin(), hospitals.end(), name);

	cout << "SORT BY NAME:" << endl << endl;
	PrintHospitalData(hospitals);
}

// Comparator function to sort by rating
bool rating(Hospital& A, Hospital& B) {
	return A.rating > B.rating;
}

// Function to sort hospitals by rating
void SortHospitalByRating(vector<Hospital> hospitals) {
	sort(hospitals.begin(), hospitals.end(), rating);

	cout << "SORT BY Rating:" << endl << endl;
	PrintHospitalData(hospitals);
}

// Comparator function to sort by available beds
bool beds(Hospital& A, Hospital& B) {
	return A.available_beds > B.available_beds;
}

// Function to sort hospitals by available beds
void SortByBedsAvailable(vector<Hospital> hospitals) {
	sort(hospitals.begin(), hospitals.end(), beds);

	cout << "SORT BY Available Beds:" << endl << endl;
	PrintHospitalData(hospitals);
}

// Comparator function to sort by bed price
bool beds_price(Hospital& A, Hospital& B) {
	return A.price < B.price;
}

// Function to sort hospitals by bed price
void SortByBedsPrice(vector<Hospital> hospitals) {
	sort(hospitals.begin(), hospitals.end(), beds_price);

	cout << "SORT BY Available Beds Price:" << endl << endl;
	PrintHospitalData(hospitals);
}

// Function to add hospital data
void AddHospitalData(vector<Hospital>& hospitals) {
	Hospital h;
	cout << "Enter Hospital Name: ";
	cin >> h.H_name;
	cout << "Enter Location: ";
	cin >> h.location;
	cout << "Enter Available Beds: ";
	cin >> h.available_beds;
	cout << "Enter Rating: ";
	cin >> h.rating;
	cout << "Enter Contact: ";
	cin >> h.contact;
	cout << "Enter Doctor Name: ";
	cin >> h.doctor_name;
	cout << "Enter Price Per Bed: ";
	cin >> h.price;
	hospitals.push_back(h);
	cout << "Hospital data added successfully.\n";
}

// Function to add patient data
void AddPatientData(vector<Patient>& patients) {
	Patient p;
	cout << "Enter Patient Name: ";
	cin >> p.P_name;
	cout << "Enter Patient ID: ";
	cin >> p.P_id;
	cout << "Enter Patient Contact: ";
	cin >> p.contact;
	cout << "Enter Booking Cost: ";
	cin >> p.price;
	patients.push_back(p);
	cout << "Patient data added successfully.\n";
}

// Function to save hospital data to file
void SaveHospitalDataToFile(const vector<Hospital>& hospitals, const string& filename) {
	ofstream file(filename);
	if (!file) {
		cout << "Error: Unable to open file for saving hospital data.\n";
		return;
	}
	for (const auto& h : hospitals) {
		file << h.H_name << "," << h.location << "," << h.available_beds << ","
			 << h.rating << "," << h.contact << "," << h.doctor_name << ","
			 << h.price << "\n";
	}
	file.close();
	cout << "Hospital data saved successfully to " << filename << ".\n";
}

// Function to load hospital data from file
void LoadHospitalDataFromFile(vector<Hospital>& hospitals, const string& filename) {
	ifstream file(filename);
	if (!file) {
		cout << "No existing hospital data found. Starting fresh.\n";
		return;
	}
	Hospital h;
	string line;
	while (getline(file, line)) {
		stringstream ss(line);
		getline(ss, h.H_name, ',');
		getline(ss, h.location, ',');
		ss >> h.available_beds;
		ss.ignore();
		ss >> h.rating;
		ss.ignore();
		getline(ss, h.contact, ',');
		getline(ss, h.doctor_name, ',');
		ss >> h.price;
		hospitals.push_back(h);
	}
	file.close();
	cout << "Hospital data loaded successfully from " << filename << ".\n";
}

int main() {
	vector<Hospital> hospitals;
	vector<Patient> patients;
	const string hospitalDataFile = "hospital_data.txt";

	// Load hospital data from file
	LoadHospitalDataFromFile(hospitals, hospitalDataFile);

	int choice;
	do {
		ClearScreen();
		SetColor(9); // Blue
		DrawBox(" HOSPITAL MANAGEMENT SYSTEM ", 50);
		SetColor(14);
		cout << (char)186 << " 1. Add Hospital Data" << std::setw(28) << ' ' << (char)186 << "\n";
		cout << (char)186 << " 2. Add Patient Data" << std::setw(29) << ' ' << (char)186 << "\n";
		cout << (char)186 << " 3. Print Hospital Data" << std::setw(26) << ' ' << (char)186 << "\n";
		cout << (char)186 << " 4. Print Patient Data" << std::setw(25) << ' ' << (char)186 << "\n";
		cout << (char)186 << " 5. Sort Hospitals by Name" << std::setw(20) << ' ' << (char)186 << "\n";
		cout << (char)186 << " 6. Sort Hospitals by Rating" << std::setw(18) << ' ' << (char)186 << "\n";
		cout << (char)186 << " 7. Sort Hospitals by Beds Available" << std::setw(8) << ' ' << (char)186 << "\n";
		cout << (char)186 << " 8. Sort Hospitals by Bed Price" << std::setw(15) << ' ' << (char)186 << "\n";
		cout << (char)186 << " 9. Print Hospitals by City" << std::setw(18) << ' ' << (char)186 << "\n";
		cout << (char)186 << " 0. Exit" << std::setw(39) << ' ' << (char)186 << "\n";
		std::cout << (char)200;
		for (int i = 0; i < 48; ++i) std::cout << (char)205;
		std::cout << (char)188 << "\n";
		SetColor(11);
		cout << "Enter your choice: ";
		SetColor(7);
		cin >> choice;

		if (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			SetColor(12);
			cout << "Invalid input. Please enter a number.\n";
			SetColor(7);
			Sleep(1200);
			continue;
		}

		switch (choice) {
		case 1:
			AddHospitalData(hospitals);
			break;
		case 2:
			AddPatientData(patients);
			break;
		case 3:
			PrintHospitalData(hospitals);
			break;
		case 4:
			PrintPatientData(patients, hospitals);
			break;
		case 5:
			SortHospitalByName(hospitals);
			break;
		case 6:
			SortHospitalByRating(hospitals);
			break;
		case 7:
			SortByBedsAvailable(hospitals);
			break;
		case 8:
			SortByBedsPrice(hospitals);
			break;
		case 9: {
			string city;
			SetColor(10);
			cout << "Enter city name: ";
			SetColor(7);
			cin >> city;
			PrintHospitalBycity(city, hospitals);
			break;
		}
		case 0:
			SetColor(10);
			cout << "Exiting the system.\n";
			SetColor(7);
			SaveHospitalDataToFile(hospitals, hospitalDataFile);
			break;
		default:
			SetColor(12);
			cout << "Invalid choice. Please try again.\n";
			SetColor(7);
		}
		SetColor(8);
		cout << "\nPress Enter to continue...";
		SetColor(7);
		cin.ignore();
		cin.get();
	} while (choice != 0);

	return 0;
}
