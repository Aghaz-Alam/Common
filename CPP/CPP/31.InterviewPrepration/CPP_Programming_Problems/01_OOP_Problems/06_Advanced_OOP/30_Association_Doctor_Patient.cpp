/*
Problem 30: Association — Doctor and Patient
File: 30_Association_Doctor_Patient.cpp

Concepts: Association, Object Relationships, Object Interaction.

Problem Statement
Create a hospital management system that demonstrates association between doctors and patients.

Requirements
1. Create a Doctor class containing doctor details.
2. Create a Patient class containing patient details.
3. Allow a doctor to consult multiple patients.
4. Allow a patient to consult different doctors.
5. Implement functions to establish and display consultation details.
6. Demonstrate that both objects can exist independently.
*/



/*
Problem 30: Association — Doctor and Patient
File: 30_Association_Doctor_Patient.cpp

Concepts: Association, Object Relationships, Object Interaction.
*/

#include <iostream>
#include <string>
#include <vector>

class Patient {
private:
    int patientId;
    std::string patientName;

public:
    // Parameterized constructor
    Patient(int patientId, std::string patientName)
        : patientId(patientId), patientName(patientName) {
        std::cout << "Patient Constructor Called: "
                  << patientName << std::endl;
    }

    // Display patient details
    void display() const {
        std::cout << "Patient ID: " << patientId << std::endl;
        std::cout << "Patient Name: " << patientName << std::endl;
    }

    // Destructor
    ~Patient() {
        std::cout << "Patient Destructor Called: "
                  << patientName << std::endl;
    }
};

class Doctor {
private:
    int doctorId;
    std::string doctorName;
    std::vector<Patient*> patients;

public:
    // Parameterized constructor
    Doctor(int doctorId, std::string doctorName)
        : doctorId(doctorId), doctorName(doctorName) {
        std::cout << "Doctor Constructor Called: "
                  << doctorName << std::endl;
    }

    // Establish consultation with a patient
    void consultPatient(Patient* patient) {
        patients.push_back(patient);
    }

    // Display doctor and consultation details
    void display() const {
        std::cout << "\nDoctor ID: " << doctorId << std::endl;
        std::cout << "Doctor Name: " << doctorName << std::endl;

        std::cout << "\nConsulted Patients:\n";

        for (const auto& patient : patients) {
            patient->display();
            std::cout << std::endl;
        }
    }

    // Destructor
    ~Doctor() {
        std::cout << "Doctor Destructor Called: "
                  << doctorName << std::endl;
    }
};

int main() {
    // Create independent Patient objects
    Patient patient1(101, "Rahul");
    Patient patient2(102, "Amit");

    // Create independent Doctor objects
    Doctor doctor1(201, "Dr. Sharma");
    Doctor doctor2(202, "Dr. Kumar");

    {
        // Doctor 1 consults multiple patients
        doctor1.consultPatient(&patient1);
        doctor1.consultPatient(&patient2);

        // Doctor 2 also consults Patient 1
        doctor2.consultPatient(&patient1);

        std::cout << "\n--- Doctor 1 Details ---" << std::endl;
        doctor1.display();

        std::cout << "\n--- Doctor 2 Details ---" << std::endl;
        doctor2.display();

        std::cout << "\n--- Leaving Scope ---" << std::endl;
    }

    std::cout << "\n--- Objects Still Exist Independently ---"
              << std::endl;

    doctor1.display();
    patient1.display();
    patient2.display();

    return 0;
}
/*
Output:
Patient Constructor Called: Rahul
Patient Constructor Called: Amit
Doctor Constructor Called: Dr. Sharma
Doctor Constructor Called: Dr. Kumar

--- Doctor 1 Details ---

Doctor ID: 201
Doctor Name: Dr. Sharma

Consulted Patients:
Patient ID: 101
Patient Name: Rahul

Patient ID: 102
Patient Name: Amit


--- Doctor 2 Details ---

Doctor ID: 202
Doctor Name: Dr. Kumar

Consulted Patients:
Patient ID: 101
Patient Name: Rahul


--- Leaving Scope ---

--- Objects Still Exist Independently ---

Doctor ID: 201
Doctor Name: Dr. Sharma

Consulted Patients:
Patient ID: 101
Patient Name: Rahul

Patient ID: 102
Patient Name: Amit

Patient ID: 101
Patient Name: Rahul
Patient ID: 102
Patient Name: Amit

Doctor Destructor Called: Dr. Kumar
Doctor Destructor Called: Dr. Sharma
Patient Destructor Called: Amit
Patient Destructor Called: Rahul
*/