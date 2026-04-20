#include <iostream>
#include <fstream>
#include <queue>
#include <string>
using namespace std;

// ---------------- STRUCTURES ----------------
struct Patient {
    int id;
    string name;
    bool critical;

    // Priority queue ke liye
    bool operator<(const Patient& p) const {
        return critical < p.critical; // critical first
    }
};

struct Doctor {
    int id;
    string name;
    bool available;
};

// ---------------- GLOBAL DATA ----------------
queue<Patient> normalQueue;
priority_queue<Patient> criticalQueue;

Doctor doctors[5];
int doctorCount = 0;

// ---------------- FUNCTIONS ----------------

// Add Doctor
void addDoctor() {
    cout << "Enter Doctor ID: ";
    cin >> doctors[doctorCount].id;
    cout << "Enter Doctor Name: ";
    cin >> doctors[doctorCount].name;
    doctors[doctorCount].available = true;
    doctorCount++;
}

// Add Patient
void addPatient() {
    Patient p;
    cout << "Enter Patient ID: ";
    cin >> p.id;
    cout << "Enter Patient Name: ";
    cin >> p.name;
    cout << "Is Critical? (1 = Yes, 0 = No): ";
    cin >> p.critical;

    if (p.critical)
        criticalQueue.push(p);
    else
        normalQueue.push(p);
}

// Assign Doctor
void assignDoctor() {
    Patient p;

    if (!criticalQueue.empty()) {
        p = criticalQueue.top();
        criticalQueue.pop();
    }
    else if (!normalQueue.empty()) {
        p = normalQueue.front();
        normalQueue.pop();
    }
    else {
        cout << "No patients available.\n";
        return;
    }

    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].available) {
            cout << "Patient " << p.name 
                 << " assigned to Doctor " 
                 << doctors[i].name << endl;

            doctors[i].available = false;
            return;
        }
    }

    cout << "No doctors available.\n";
}

// Save Data to File
void saveData() {
    ofstream file("hospital.txt");

    file << "Doctors:\n";
    for (int i = 0; i < doctorCount; i++) {
        file << doctors[i].id << " "
             << doctors[i].name << endl;
    }

    file.close();
    cout << "Data saved to file.\n";
}

// Show Menu
void menu() {
    cout << "\n--- Hospital Management System ---\n";
    cout << "1. Add Doctor\n";
    cout << "2. Add Patient\n";
    cout << "3. Assign Doctor\n";
    cout << "4. Save Data\n";
    cout << "5. Exit\n";
}

// ---------------- MAIN ----------------
int main() {
    int choice;

    do {
        menu();
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addDoctor(); break;
            case 2: addPatient(); break;
            case 3: assignDoctor(); break;
            case 4: saveData(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice\n";
        }

    } while (choice != 5);

    return 0;
}
