#include <iostream>
#include <string>
#include <fstream>
using namespace std;

const int MAX_PATIENTS = 1000;
const int MAX_DOCTORS = 100;
const int MAX_PATIENTS_PER_DOCTOR = 50;

int totalPatientsAdded = 0;
int admittedPatients[MAX_DOCTORS][MAX_PATIENTS_PER_DOCTOR + 1];
int deceasedPatients[MAX_DOCTORS][MAX_PATIENTS_PER_DOCTOR + 1];
int admittedCount[MAX_DOCTORS] = {0};
int deceasedCount[MAX_DOCTORS] = {0};

class Patient
{
protected:
    bool isPatientPresent[MAX_PATIENTS];
    int patientIds[MAX_PATIENTS];
    string patientNames[MAX_PATIENTS];
    int patientCount = 0;

public:
    Patient()
    {
        for (int i = 0; i < MAX_PATIENTS; i++)
            isPatientPresent[i] = false;
    }

    void operator++()
    {
        if (patientCount >= MAX_PATIENTS)
        {
            cout << "Patient limit reached!\n";
            return;
        }

        string name;
        int id;
        cout << "\nEnter Patient Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Patient ID: ";
        cin >> id;

        try
        {
            if (id >= 1000)
                throw "Patient ID must be less than 1000!";
            isPatientPresent[patientCount] = true;
            patientIds[patientCount] = id;
            patientNames[patientCount] = name;
            totalPatientsAdded++;
            patientCount++;
            cout << "Patient \"" << name << "\" with ID " << id << " added successfully.\n";
        }
        catch (const char *msg)
        {
            cout << "Error: " << msg << endl;
        }
    }

    void removePatient()
    {
        string name;
        cout << "\nEnter Patient Name to Remove: ";
        cin.ignore();
        getline(cin, name);

        bool found = false;
        for (int i = 0; i < patientCount; i++)
        {
            if (patientNames[i] == name && isPatientPresent[i])
            {
                found = true;
                isPatientPresent[i] = false;
                cout << "Patient \"" << name << "\" removed successfully.\n";
                totalPatientsAdded--;
                break;
            }
        }
        if (!found)
            cout << "Patient not found in the hospital records.\n";
    }

    void displayPatients()
    {
        cout << "\nPatients in Hospital:\n";
        int displayCount = 0;
        for (int i = 0; i < patientCount; i++)
        {
            if (isPatientPresent[i])
            {
                cout << "- " << patientNames[i] << " (ID: " << patientIds[i] << ")\n";
                displayCount++;
            }
        }
        if (displayCount == 0)
            cout << "No patients available.\n";
        cout << "Total Patients: " << totalPatientsAdded << "\n";
    }

    void savePatientsToFile()
    {
        ofstream fout("PatientsData.txt");
        if (!fout)
        {
            cout << "Error creating PatientsData.txt file.\n";
            return;
        }

        fout << "===== Hospital Patients Data =====\n";
        for (int i = 0; i < patientCount; i++)
        {
            if (isPatientPresent[i])
                fout << "Patient ID: " << patientIds[i] << " | Patient Name: " << patientNames[i] << "\n";
        }
        fout << "Total Patients: " << totalPatientsAdded << "\n";
        fout.close();
        cout << "\nPatients data saved successfully.\n";
    }

    friend class Doctor;
    friend class Receptionist;
};

class Registration
{
protected:
    int doctorIds[MAX_DOCTORS];
    bool isDoctorActive[MAX_DOCTORS];
    int doctorCount = 0;

public:
    void addDoctor()
    {
        if (doctorCount >= MAX_DOCTORS)
        {
            cout << "Doctor limit reached!\n";
            return;
        }

        int newId;
        cout << "\nEnter Doctor ID: ";
        cin >> newId;

        try
        {
            if (newId <= 1000)
                throw "Doctor ID must be greater than 1000!";
            doctorIds[doctorCount] = newId;
            isDoctorActive[doctorCount] = true;
            doctorCount++;
            cout << "Doctor with ID " << newId << " added successfully.\n";
        }
        catch (const char *msg)
        {
            cout << "Error: " << msg << endl;
        }
    }

    void removeDoctor()
    {
        int id;
        cout << "\nEnter Doctor ID to Remove: ";
        cin >> id;

        bool found = false;
        for (int i = 0; i < doctorCount; i++)
        {
            if (doctorIds[i] == id && isDoctorActive[i])
            {
                isDoctorActive[i] = false;
                cout << "Doctor with ID " << id << " removed successfully.\n";
                found = true;
                break;
            }
        }
        if (!found)
            cout << "Doctor ID not found.\n";
    }

    virtual void displayRole() const
    {
        cout << "Role: Hospital Member\n";
    }

    void displayAllDoctors()
    {
        cout << "\n--- All Registered Doctors ---\n";
        for (int i = 0; i < doctorCount; i++)
        {
            if (isDoctorActive[i])
                cout << doctorIds[i] << endl;
        }
    }

    void saveDoctorsToFile()
    {
        ofstream fout("DoctorsData.txt");
        if (!fout)
        {
            cout << "Error creating DoctorsData.txt file.\n";
            return;
        }

        fout << "===== Registered Doctors =====\n";
        for (int i = 0; i < doctorCount; i++)
        {
            fout << "Doctor ID: " << doctorIds[i]
                 << " | Status: " << (isDoctorActive[i] ? "Active" : "Inactive") << "\n";
        }
        fout.close();
        cout << "\nDoctors data saved successfully.\n";
    }

    friend class Receptionist;
};

class Receptionist : public Patient, public Registration
{
public:
    void displayRole() const
    {
        cout << "Role: Receptionist (Can Admit/Discharge Patients)\n";
    }

    void admitPatients(Patient &pObj, Registration &rObj)
    {
        int enteredDoctorId;
        cout << "\nEnter Doctor ID: ";
        cin >> enteredDoctorId;

        int docIndex = -1;
        for (int i = 0; i < rObj.doctorCount; i++)
        {
            if (enteredDoctorId == rObj.doctorIds[i])
            {
                docIndex = i;
                break;
            }
        }

        if (docIndex == -1)
        {
            cout << "Doctor ID not found.\n";
            return;
        }

        cout << "How many patients to admit? ";
        int num;
        cin >> num;

        admittedPatients[docIndex][0] = enteredDoctorId;
        admittedCount[docIndex] = num + 1;

        for (int i = 1; i <= num; i++)
        {
            cout << "Enter Patient ID: ";
            int pid;
            cin >> pid;
            admittedPatients[docIndex][i] = pid;

            for (int j = 0; j < pObj.patientCount; j++)
            {
                if (pObj.patientIds[j] == pid && pObj.isPatientPresent[j])
                {
                    pObj.isPatientPresent[j] = false;
                    totalPatientsAdded--;
                    break;
                }
            }
        }
        cout << "Patients admitted successfully under Doctor ID " << enteredDoctorId << ".\n";
    }

    void dischargePatients(Patient &pObj, Registration &rObj)
    {
        int docId;
        cout << "\nEnter Doctor ID: ";
        cin >> docId;

        int docIndex = -1;
        for (int i = 0; i < rObj.doctorCount; i++)
        {
            if (rObj.doctorIds[i] == docId)
            {
                docIndex = i;
                break;
            }
        }

        if (docIndex == -1 || admittedCount[docIndex] == 0)
        {
            cout << "No patients admitted under this doctor.\n";
            return;
        }

        cout << "How many patients to discharge? ";
        int n;
        cin >> n;

        for (int i = 0; i < n; i++)
        {
            cout << "Enter Patient ID: ";
            int id;
            cin >> id;

            bool found = false;
            for (int j = 1; j < admittedCount[docIndex]; j++)
            {
                if (admittedPatients[docIndex][j] == id)
                {
                    found = true;
                    admittedPatients[docIndex][j] = -1;

                    // Add back to hospital
                    for (int k = 0; k < pObj.patientCount; k++)
                    {
                        if (!pObj.isPatientPresent[k])
                        {
                            pObj.isPatientPresent[k] = true;
                            pObj.patientIds[k] = id;
                            totalPatientsAdded++;
                            break;
                        }
                    }
                    break;
                }
            }
            if (found)
                cout << "Patient with ID " << id << " discharged successfully.\n";
            else
                cout << "Patient not found.\n";
        }
    }

    void markDeceased(Patient &pObj, Registration &rObj, int count)
    {
        int enteredDoctorId;
        cout << "\nEnter Doctor ID: ";
        cin >> enteredDoctorId;

        int docIndex = -1;
        for (int i = 0; i < rObj.doctorCount; i++)
        {
            if (enteredDoctorId == rObj.doctorIds[i])
            {
                docIndex = i;
                break;
            }
        }

        if (docIndex == -1)
        {
            cout << "Doctor ID not found.\n";
            return;
        }

        deceasedPatients[docIndex][0] = enteredDoctorId;
        deceasedCount[docIndex] = count + 1;

        for (int i = 1; i <= count; i++)
        {
            cout << "Enter Patient ID: ";
            int id;
            cin >> id;
            deceasedPatients[docIndex][i] = id;

            for (int j = 0; j < pObj.patientCount; j++)
            {
                if (pObj.patientIds[j] == id && pObj.isPatientPresent[j])
                {
                    pObj.isPatientPresent[j] = false;
                    totalPatientsAdded--;
                    break;
                }
            }
        }
        cout << "Deceased patients recorded successfully.\n";
    }
};

class Doctor : public Registration
{
public:
    void displayRole() const
    {
        cout << "Role: Doctor (Can Search Patients)\n";
    }

    void searchPatient(Patient &pObj)
    {
        string name;
        cout << "\nEnter Patient Name to Search: ";
        cin.ignore();
        getline(cin, name);

        bool found = false;
        for (int i = 0; i < pObj.patientCount; i++)
        {
            if (pObj.isPatientPresent[i] && pObj.patientNames[i] == name)
            {
                cout << "Patient \"" << name << "\" is admitted in hospital.\n";
                found = true;
            }
        }
        if (!found)
            cout << "Patient \"" << name << "\" not found.\n";
    }
};

int main()
{
    Patient patientManager;
    Registration regManager;
    Doctor doctorUser;
    Receptionist receptionistUser;

    cout << "================ Hospital Management System ================\n";

    while (true)
    {
        cout << "\n1. Add Patients\n2. Remove Patients\n3. Add Doctors\n4. Remove Doctors\n"
                "5. Save Data to File\n6. Display Patients\n7. Search Patient (Doctor)\n"
                "8. Admit Patients\n9. Discharge Patients\n10. Mark Deceased\n"
                "11. Display Role\n12. Display Doctor IDs\n13. Exit\n";

        int choice;
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            int n;
            cout << "\nHow many patients to add? ";
            cin >> n;
            for (int i = 0; i < n; i++)
                ++patientManager;
            break;
        }
        case 2:
        {
            int n;
            cout << "\nHow many patients to remove? ";
            cin >> n;
            for (int i = 0; i < n; i++)
                patientManager.removePatient();
            break;
        }
        case 3:
        {
            int n;
            cout << "\nHow many doctors to add? ";
            cin >> n;
            for (int i = 0; i < n; i++)
                doctorUser.addDoctor();
            break;
        }
        case 4:
        {
            int n;
            cout << "\nHow many doctors to remove? ";
            cin >> n;
            for (int i = 0; i < n; i++)
                doctorUser.removeDoctor();
            break;
        }
        case 5:
            patientManager.savePatientsToFile();
            doctorUser.saveDoctorsToFile();
            break;

        case 6:
            patientManager.displayPatients();
            break;

        case 7:
            doctorUser.searchPatient(patientManager);
            break;

        case 8:
            receptionistUser.admitPatients(patientManager, doctorUser);
            break;

        case 9:
            receptionistUser.dischargePatients(patientManager, doctorUser);
            break;

        case 10:
        {
            int n;
            cout << "Enter how many deceased patients: ";
            cin >> n;
            receptionistUser.markDeceased(patientManager, doctorUser, n);
            break;
        }

        case 11:
        {
            cout << "\n--- Demonstrating POLYMORPHISM ---\n";
            Registration *ptr;
            ptr = &doctorUser;
            ptr->displayRole();
            ptr = &receptionistUser;
            ptr->displayRole();
            break;
        }

        case 12:
            doctorUser.displayAllDoctors();
            break;

        case 13:
            cout << "Exiting the program. Thank you!\n";
            return 0;

        default:
            cout << "Invalid choice.\n";
        }
    }
}