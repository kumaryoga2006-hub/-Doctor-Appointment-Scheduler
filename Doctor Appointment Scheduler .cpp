#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

// ============================================================================
// CLASS: Doctor
// ============================================================================
// Manages doctor information including name, specialty, and available slots
// Demonstrates: Data members, Constructor, Operator Overloading

class Doctor {
public:
    string name;           // Doctor's name
    string speciality;     // Medical specialty (Cardiologist, Dentist, etc.)
    int slots;            // Number of available appointment slots

    // Constructor with default parameters
    Doctor(string n = "", string s = "", int sl = 0) {
        name = n;
        speciality = s;
        slots = sl;
    }

    // Operator Overloading: += operator
    // Decrements available slots when an appointment is booked
    // Example: doctor += 1;  // Books one slot
    Doctor operator += (int x) {
        slots -= x;  // Reduce available slots
        if (slots < 0) slots = 0;  // Prevent negative slots
        return *this;
    }

    // Display doctor information in a formatted manner
    void display() {
        cout << "\nDoctor Name: " << name 
             << "\nSpeciality: " << speciality 
             << "\nAvailable Slots: " << slots << endl;
        cout << "-----------------------------------" << endl;
    }

    // Display doctor info in single line (for list view)
    void displayOneLine() {
        cout << "| " << name << " | " << speciality 
             << " | Slots: " << slots << endl;
    }
};

// ============================================================================
// CLASS: Appointment
// ============================================================================
// Inherits from Doctor class and adds patient-specific information
// Demonstrates: Inheritance, File I/O, Constructor with object parameter

class Appointment : public Doctor {
public:
    string patient;    // Patient name
    int age;          // Patient age

    // Constructor: Takes patient details and doctor information
    Appointment(string p = "", int a = 0, Doctor d = Doctor()) {
        patient = p;
        age = a;
        // Copy doctor information using inheritance
        name = d.name;
        speciality = d.speciality;
        slots = d.slots;
    }

    // Save appointment record to file
    // Demonstrates: File I/O, ofstream, data persistence
    void saveToFile() {
        ofstream file("appointments.txt", ios::app);  // Append mode
        if (file.is_open()) {
            file << "Patient: " << patient 
                 << " | Age: " << age 
                 << " | Doctor: " << name 
                 << " | Speciality: " << speciality << endl;
            file.close();
            cout << "\n✓ Appointment saved successfully!" << endl;
        } else {
            cout << "\n✗ Error: Could not open file!" << endl;
        }
    }

    // Display appointment details
    void display() {
        cout << "\n=== Appointment Details ===" << endl;
        cout << "Patient Name: " << patient << endl;
        cout << "Patient Age: " << age << endl;
        cout << "Doctor Name: " << name << endl;
        cout << "Speciality: " << speciality << endl;
        cout << "=============================" << endl;
    }
};

// ============================================================================
// CLASS: Scheduler
// ============================================================================
// Orchestrates all appointment scheduling operations
// Demonstrates: Vector, Object management, User interaction

class Scheduler {
private:
    vector<Doctor> doctors;           // Store all registered doctors
    vector<Appointment> appointments; // Store all booked appointments

public:
    // Add a new doctor to the system
    void addDoctor() {
        string name, speciality;
        int slots;

        cout << "\n=== Add New Doctor ===" << endl;
        cout << "Enter doctor name: ";
        cin.ignore();  // Clear input buffer
        getline(cin, name);

        cout << "Enter speciality (e.g., Cardiologist, Dentist): ";
        getline(cin, speciality);

        cout << "Enter available slots: ";
        cin >> slots;

        Doctor doc(name, speciality, slots);
        doctors.push_back(doc);

        cout << "\n✓ Doctor added successfully!" << endl;
    }

    // Display all registered doctors
    void displayAllDoctors() {
        if (doctors.empty()) {
            cout << "\n✗ No doctors registered yet!" << endl;
            return;
        }

        cout << "\n=== All Registered Doctors ===" << endl;
        cout << "-----------------------------------" << endl;
        for (int i = 0; i < doctors.size(); i++) {
            doctors[i].displayOneLine();
        }
        cout << "-----------------------------------" << endl;
    }

    // Book an appointment for a patient
    void bookAppointment() {
        if (doctors.empty()) {
            cout << "\n✗ No doctors available! Please add doctors first." << endl;
            return;
        }

        string patientName, doctorName;
        int age;

        cout << "\n=== Book Appointment ===" << endl;
        cout << "Enter patient name: ";
        cin.ignore();
        getline(cin, patientName);

        cout << "Enter patient age: ";
        cin >> age;

        cout << "Enter doctor name: ";
        cin.ignore();
        getline(cin, doctorName);

        // Find the doctor in the list
        bool found = false;
        for (int i = 0; i < doctors.size(); i++) {
            if (doctors[i].name == doctorName) {
                // Check if slots are available
                if (doctors[i].slots > 0) {
                    // Book appointment
                    doctors[i] += 1;  // Use operator overloading to reduce slots
                    
                    Appointment apt(patientName, age, doctors[i]);
                    apt.slots = doctors[i].slots;  // Update slots
                    appointments.push_back(apt);
                    apt.saveToFile();  // Save to file

                    cout << "\n✓ Appointment booked successfully!" << endl;
                    apt.display();
                } else {
                    cout << "\n✗ No slots available with " << doctorName << endl;
                }
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "\n✗ Doctor not found! Please enter correct name." << endl;
        }
    }

    // Display all booked appointments
    void displayAllAppointments() {
        if (appointments.empty()) {
            cout << "\n✗ No appointments booked yet!" << endl;
            return;
        }

        cout << "\n=== All Booked Appointments ===" << endl;
        cout << "-----------------------------------" << endl;
        for (int i = 0; i < appointments.size(); i++) {
            appointments[i].display();
        }
        cout << "-----------------------------------" << endl;
    }

    // Load appointments from file (for future use)
    void loadAppointmentsFromFile() {
        ifstream file("appointments.txt");
        if (file.is_open()) {
            cout << "\n=== Previous Appointments (from file) ===" << endl;
            cout << "-----------------------------------" << endl;
            string line;
            while (getline(file, line)) {
                cout << line << endl;
            }
            cout << "-----------------------------------" << endl;
            file.close();
        } else {
            cout << "\n(No previous appointments found)" << endl;
        }
    }

    // Main menu and program control
    void mainMenu() {
        int choice;
        bool running = true;

        while (running) {
            cout << "\n╔════════════════════════════════════════╗" << endl;
            cout << "║  🏥 Doctor Appointment Scheduler 🏥     ║" << endl;
            cout << "╚════════════════════════════════════════╝" << endl;
            cout << "\n1. Add Doctor" << endl;
            cout << "2. Display All Doctors" << endl;
            cout << "3. Book Appointment" << endl;
            cout << "4. Display All Appointments" << endl;
            cout << "5. View Previous Appointments (from file)" << endl;
            cout << "6. Exit" << endl;
            cout << "\nEnter your choice (1-6): ";
            cin >> choice;

            switch (choice) {
                case 1:
                    addDoctor();
                    break;
                case 2:
                    displayAllDoctors();
                    break;
                case 3:
                    bookAppointment();
                    break;
                case 4:
                    displayAllAppointments();
                    break;
                case 5:
                    loadAppointmentsFromFile();
                    break;
                case 6:
                    cout << "\n✓ Thank you for using Doctor Appointment Scheduler!" << endl;
                    cout << "👋 Goodbye!\n" << endl;
                    running = false;
                    break;
                default:
                    cout << "\n✗ Invalid choice! Please enter 1-6." << endl;
            }
        }
    }
};

// ============================================================================
// MAIN FUNCTION - Program Entry Point
// ============================================================================

int main() {
    // Display welcome message
    cout << "\n╔════════════════════════════════════════╗" << endl;
    cout << "║   Welcome to Doctor Appointment       ║" << endl;
    cout << "║            Scheduler v1.0             ║" << endl;
    cout << "║  An OOP Mini-Project in C++           ║" << endl;
    cout << "╚════════════════════════════════════════╝" << endl;

    // Create scheduler object and run main menu
    Scheduler scheduler;
    scheduler.mainMenu();

    return 0;  // Program ends successfully
}
