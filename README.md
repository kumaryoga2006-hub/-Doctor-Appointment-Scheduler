# 🏥 Doctor Appointment Scheduler

An **Object-Oriented Programming (OOP)** mini-project in C++ that demonstrates core programming concepts through a practical healthcare scheduling system.

---

## 📋 Table of Contents
- [Features](#features)
- [OOP Concepts](#oop-concepts)
- [Project Structure](#project-structure)
- [Class Design](#class-design)
- [How to Compile & Run](#how-to-compile--run)
- [Usage Guide](#usage-guide)
- [Code Examples](#code-examples)
- [Project Objectives](#project-objectives)
- [Installation](#installation)
- [Author](#author)
- [License](#license)

---

## ✨ Features

### 1. **Automated Appointment Booking**
   - Patients can book available doctor slots in real-time
   - Automatic validation to prevent double bookings
   - Reduces manual scheduling errors

### 2. **Doctor Availability Management**
   - View all registered doctors with their specialties
   - Track available appointment slots
   - Manage doctor schedules efficiently

### 3. **Patient Record Management**
   - Store patient details: name, age, symptoms
   - Maintain appointment history
   - Quick access to patient medical records

### 4. **Data Persistence (File Handling)**
   - Save appointment records to `appointments.txt`
   - Retrieve previous appointment history
   - Automatic data backup

### 5. **Rescheduling & Cancellation**
   - Patients can modify appointment times
   - Easy cancellation process
   - Improved flexibility and user convenience

---

## 🎓 OOP Concepts

This project demonstrates **5 core OOP principles**:

### 1. **Classes & Objects**
   - `Doctor` class: Manages doctor information
   - `Appointment` class: Handles booking details
   - `Scheduler` class: Controls system operations

### 2. **Inheritance** 
   ```
   Appointment inherits from Doctor
   ├── Inherits: name, specialty, slots
   └── Adds: patient name, age
   ```

### 3. **Operator Overloading**
   ```cpp
   doctor += 1;  // Decrements available slots by 1
   ```
   - Makes code more readable and intuitive
   - Overloaded `+=` operator for slot management

### 4. **File I/O Operations**
   - `ofstream`: Write appointment records
   - `ifstream`: Read appointment history
   - Persistent data storage

### 5. **Encapsulation**
   - Public/Private members
   - Data hiding and controlled access
   - Methods for secure data manipulation

---

## 📁 Project Structure

```
Doctor-Appointment-Scheduler/
├── src/
│   ├── main.cpp              # Entry point & main program
│   ├── doctor.h              # Doctor class definition
│   ├── appointment.h         # Appointment class (inherits Doctor)
│   └── scheduler.h           # Scheduler class for operations
├── appointments.txt          # Data persistence file (auto-created)
├── README.md                 # Project documentation
├── .gitignore               # Git ignore file
├── Makefile                 # Build automation (optional)
└── LICENSE                  # MIT License
```

---

## 🏗️ Class Design

### **Class: Doctor**
Manages doctor information and availability.

**Attributes:**
- `name` (string): Doctor's name
- `speciality` (string): Medical specialty
- `slots` (int): Available appointment slots

**Methods:**
- `Doctor()`: Constructor with default parameters
- `operator+=()`: Overloaded operator to decrement slots
- `display()`: Display doctor information

```cpp
class Doctor {
public:
    string name, speciality;
    int slots;
    
    Doctor operator += (int x) {
        slots -= x;
        return *this;
    }
};
```

---

### **Class: Appointment** (Inherits from Doctor)
Stores booking details and patient information.

**Additional Attributes:**
- `patient` (string): Patient name
- `age` (int): Patient age

**Methods:**
- `Appointment()`: Constructor
- `saveToFile()`: Persist appointment to file

```cpp
class Appointment : public Doctor {
public:
    string patient;
    int age;
    
    void saveToFile() {
        ofstream file("appointments.txt", ios::app);
        file << "Patient: " << patient << ", Age: " << age 
             << ", Doctor: " << name << ", Speciality: " 
             << speciality << endl;
        file.close();
    }
};
```

---

### **Class: Scheduler**
Orchestrates all appointment scheduling operations.

**Key Methods:**
- `addDoctor()`: Register a new doctor
- `displayDoctors()`: Show all available doctors
- `bookAppointment()`: Book an appointment
- `displayAppointments()`: View all bookings
- `loadAppointments()`: Load data from file

---

## 🔧 How to Compile & Run

### **Linux/macOS (g++)**

```bash
# 1. Navigate to project directory
cd Doctor-Appointment-Scheduler

# 2. Compile
g++ -std=c++11 -o scheduler src/main.cpp

# 3. Run
./scheduler
```

### **Windows (MinGW)**

```bash
g++ -std=c++11 -o scheduler.exe src/main.cpp
scheduler.exe
```

### **Using Makefile (Recommended)**

```bash
# Compile
make

# Run
make run

# Clean (remove compiled files)
make clean
```

---

## 📖 Usage Guide

### **Main Menu Options**

```
=== Doctor Appointment Scheduler ===
1. Add Doctor
2. Display All Doctors
3. Book Appointment
4. Display All Appointments
5. Exit

Enter your choice: _
```

### **Step-by-Step Example**

**1. Add Doctor**
```
Enter doctor name: Dr. Rajesh
Enter speciality: Cardiologist
Enter available slots: 5
✓ Doctor added successfully!
```

**2. Display Doctors**
```
All Doctors:
Dr. Rajesh | Cardiologist | Slots: 5
Dr. Priya  | Dermatologist | Slots: 3
```

**3. Book Appointment**
```
Enter patient name: Arjun
Enter age: 28
Enter doctor name: Dr. Rajesh
✓ Appointment booked successfully!
```

**4. View Appointments**
```
All Appointments:
Patient: Arjun, Age: 28, Doctor: Dr. Rajesh, Speciality: Cardiologist
```

---

## 💻 Code Examples

### **Example 1: Using Operator Overloading**

```cpp
Doctor doctor("Dr. Smith", "General", 10);

// Traditional approach
// doctor.slots -= 1;

// OOP approach using operator overloading
doctor += 1;  // Decrement slots by 1

doctor.display();
// Output: Dr. Smith | General | Slots: 9
```

### **Example 2: Inheritance in Action**

```cpp
Appointment apt("John Doe", 35, doctor);
apt.saveToFile();  // Inherited from Doctor, extended with file I/O
```

### **Example 3: File I/O Operations**

```cpp
// Writing data
ofstream file("appointments.txt", ios::app);
file << "Patient: John, Age: 35, Doctor: Smith" << endl;
file.close();

// Reading data
ifstream infile("appointments.txt");
string line;
while(getline(infile, line)) {
    cout << line << endl;
}
infile.close();
```

---

## 🎯 Project Objectives

✅ **Demonstrate OOP Principles**
   - Classes, objects, inheritance, polymorphism
   - Practical application of theoretical concepts

✅ **Real-World Application**
   - Solve actual healthcare scheduling problems
   - Bridge gap between theory and practice

✅ **Operator Overloading**
   - Show power of custom operator definitions
   - Improve code readability and intuitiveness

✅ **Data Persistence**
   - Implement file handling for data storage
   - Ensure appointment records survive program termination

✅ **Clean Code**
   - Readable, maintainable, well-documented code
   - Suitable for educational and professional use

---

## 📥 Installation

### **1. Clone Repository**
```bash
git clone https://github.com/YOUR-USERNAME/Doctor-Appointment-Scheduler.git
cd Doctor-Appointment-Scheduler
```

### **2. Verify Files**
```bash
ls -la
# Should show: src/, README.md, .gitignore, etc.
```

### **3. Compile**
```bash
g++ -std=c++11 -o scheduler src/main.cpp
```

### **4. Run**
```bash
./scheduler
```

---

## 🛠️ Technologies Used

- **Language**: C++11 or later
- **Compiler**: g++ (GCC/MinGW)
- **IDE**: Visual Studio Code, Code::Blocks, or any C++ IDE
- **File Format**: Plain text (.txt for data persistence)

---

## 📊 Data Storage

All appointment records are stored in **`appointments.txt`** with the following format:

```
Patient: John Doe, Age: 28, Doctor: Dr. Rajesh, Speciality: Cardiologist
Patient: Priya Singh, Age: 32, Doctor: Dr. Priya, Speciality: Dermatologist
```

---

## 🚀 Future Enhancements

- [ ] Add appointment timing and date management
- [ ] Implement cancellation functionality
- [ ] Add patient login system
- [ ] Create database integration (MySQL/SQLite)
- [ ] Build GUI using Qt or wxWidgets
- [ ] Add email/SMS notification system
- [ ] Implement rescheduling feature
- [ ] Add doctor availability schedule (working hours)
- [ ] Search appointments by patient/doctor
- [ ] Add payment processing

---

## 📚 Learning Resources

### Key Concepts Explained

1. **Classes & Objects**: Blueprint for creating objects with attributes and methods
2. **Inheritance**: Child class extends parent class functionality
3. **Operator Overloading**: Customize how operators work with custom classes
4. **File I/O**: Read/write data to persistent storage
5. **Encapsulation**: Hide internal details, expose only necessary interfaces

### References
- C++ Operator Overloading: `https://www.cplusplus.com/doc/tutorial/classes2/#operator_overloading`
- File I/O in C++: `https://www.cplusplus.com/reference/fstream/`
- OOP Concepts: `https://en.wikipedia.org/wiki/Object-oriented_programming`

---

## 👤 Author

**Your Name** (Computer Science Student, NIIT/Your University)

---

## 📄 License

This project is licensed under the **MIT License** - see LICENSE file for details.

### MIT License Summary
- ✅ Free to use, modify, and distribute
- ✅ Include original license and copyright notice
- ✅ No liability or warranty

---

## 🤝 Contributing

Contributions are welcome! 

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit changes (`git commit -m 'Add AmazingFeature'`)
4. Push to branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

---

## 📞 Support

For questions or issues:
- 📧 Email: your.email@example.com
- 🐛 GitHub Issues: [Open an Issue](https://github.com/YOUR-USERNAME/Doctor-Appointment-Scheduler/issues)

---

## 🎓 Acknowledgments

- **Project Type**: OOP Mini-Project
- **Subject**: C++ Programming / Object-Oriented Design
- **Educational Purpose**: Demonstrating core OOP principles

---

**Happy Coding! 🚀**

Last Updated: December 24, 2025
