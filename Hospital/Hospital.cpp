#include<iostream>
#include<fstream>
#include<stdio.h>
#include<iomanip>

using namespace std;

// ================= ADMIN DATA ================

string adminName, adminPass;
string newAdminName, newAdminPass;

// =================== SAVE ADMIN =================
void saveAdmin(){ 
    ofstream file("admin_data.txt");
    file << newAdminName << " " << newAdminPass;
    file.close();
    
}

// =================== READ ADMIN =================
void readAdmin(){
    ifstream file("admin_data.txt");
    if(file.is_open()){
        file >> adminName >> adminPass;
    }
    
}

// ================= ADMIN SIGNUP ==================
//These values are stored in variables temporarily
void adminSignup(){
    system("cls");
    cout << "\n--- Admin Sign Up ---\n";
    cout << "Enter new Admin ID: ";
    cin >> newAdminName;
    cout << "Enter Password: ";
    cin >> newAdminPass;
//This function saves admin data into a file permanently
    saveAdmin();
    system("cls");
    cout << "\nAdmin created successfully!\n";
}

// ================= ADMIN LOGIN ====================
bool adminLogin(){
    system("cls");
    string id, pass; // it is another variable which ask from user to match with the file 
    cout << "\n--- Admin Login ---\n";
    cout << "Enter ID: ";
    cin >> id;
    cout << "Enter Password: ";
    cin >> pass;

    readAdmin();// it read data from the function admin_data.txt which are present in readadmin func.

    if(id == adminName && pass == adminPass){
        system("cls");
        cout << "\nLogin Successful!\n";
        return true;
    } else{
        system("cls");
        cout << "\nInvalid ID or Password!\n";
        return false;
    }
}

// ================= ADD PATIENT =====================
void addPatient(){
    system("cls");

    int id;
    string name, address, phone, disease, doctor;

    cout << "\nEnter Patient ID: ";
    cin >> id;

    cout << "Enter Name: ";
    cin >> name;

    cout << "Enter Address: ";
    cin >> address;

    cout << "Enter Phone Number: ";
    cin >> phone;

    cout << "Enter Disease: ";
    cin >> disease;

    cout << "Enter Doctor Name: ";
    cin >> doctor;

    ofstream out("patient_data.txt", ios::app);

    out << id << " "
        << name << " "
        << address << " "
        << phone << " "
        << disease << " "
        << doctor << endl;

    out.close();

    system("cls");
    cout << "\nPatient Added Successfully!\n";
}

// ================= SHOW ALL PATIENTS ===============
void showAllPatients(){
    system("cls");

    ifstream file("patient_data.txt");

    int id;
    string name, address, phone, disease, doctor;

    cout << "\n--- All Patients ---\n\n";

    cout << left // algin all text from the left
         << setw(8) << "ID"  
         << setw(12) << "Name"
         << setw(12) << "Address" 
         << setw(12) << "Phone"
         << setw(12) << "Disease"
         << setw(12) << "Doctor" << endl;

    cout << string(70, '-') << endl; // prints a line of 70 dashesh

    while(file >> id >> name >> address >> phone >> disease >> doctor){ 
//Read one patient record from file again and again until file finishes
        cout << left
             << setw(8) << id
             << setw(12) << name
             << setw(12) << address
             << setw(12) << phone
             << setw(12) << disease
             << setw(12) << doctor << endl;
    }

    file.close();
}

// =============== REMOVE PATIENT =====================
void removePatient(){
    system("cls");

    int rid;
    cout << "\nEnter Patient ID to Remove: ";
    cin >> rid;

    ifstream in("patient_data.txt");
    ofstream temp("temp.txt");

    int id;
    string name, address, phone, disease, doctor;
    bool removed = false;

    while(in >> id >> name >> address >> phone >> disease >> doctor){
        if(id == rid){
        	// if patient id is matched which skiped and not store temp file
            removed = true;
        } else{
        	// if id matched does not copy in temp file and others stores in temp file
            temp << id << " "
                 << name << " "
                 << address << " "
                 << phone << " "
                 << disease << " "
                 << doctor << endl;
        }
    }

    in.close();
    temp.close();

    remove("patient_data.txt");
    rename("temp.txt", "patient_data.txt");

    system("cls");

    if(removed){
	cout << "\nPatient Removed Successfully!\n";}
	
	
    else{
	
	 cout << "\nPatient Not Found!\n";}
}

// =============== SHOW PATIENTS BY THE NAME OF DOCTOR ===========
void showPatientsByDoctor(){
    system("cls");

    string doc;
    cout << "\nEnter Doctor Name: ";
    cin >> doc;

    ifstream file("patient_data.txt");

    int id;
    string name, address, phone, disease, doctor;
    bool found = false;

    cout << "\n--- Patients Assigned to Doctor " << doc << " ---\n";

    while(file >> id >> name >> address >> phone >> disease >> doctor){
        if(doctor == doc){
            found = true;
            cout << "ID: " << id << "  |  Name: " << name
                 << "  |  Disease: " << disease 
                 << "  |  Phone: " << phone << endl;
        }
    }

    if(!found){
        cout << "\nNo patients assigned to this doctor.\n";
    }
}

// ================= PATIENT LOGIN ====================
void patientLogin(){
    system("cls");

    int pid;
    cout << "\nEnter your Patient ID: ";
    cin >> pid;

    ifstream file("patient_data.txt");

    int id;
    string name, address, phone, disease, doctor;
    bool found = false;

    while(file >> id >> name >> address >> phone >> disease >> doctor){
        if(id == pid){
            found = true;
            system("cls");
            cout << "\n--- Your Details ---\n";
            cout << "Name: " << name << endl;
            cout << "Address: " << address << endl;
            cout << "Phone: " << phone << endl;
            cout << "Disease: " << disease << endl;
            cout << "Doctor: " << doctor << endl;
            break;
        }
    }

    if(!found){
        system("cls");
        cout << "\nPatient ID Not Found!\n";
    }

    file.close();
}

// ================= ADMIN MENU =======================
void adminMenu(){
    int choice;

    do{
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Add Patient\n";
        cout << "2. Remove Patient\n";
        cout << "3. Show All Patients \n";
        cout << "4. Show Patients By The Name Doctor\n";
        cout << "5. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice){
            case 1: addPatient();
			 break;
            case 2: removePatient();
			 break;
            case 3: showAllPatients();
			 break;
            case 4: showPatientsByDoctor();
			 break;
            case 5: system("cls");
			 break;
            default: cout << "Invalid Choice!\n";
        }
    }while(choice != 5);
}

// ================= MAIN ============================
int main(){
    int mainChoice;

    do{
        cout << "\n=== Hospital Management System ===\n";
        cout << "1. Admin\n";
        cout << "2. Patient Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> mainChoice;

        if(mainChoice == 1) {
            int op;
            cout << "1. Admin Login\n";
            cout << "2. Admin Sign Up\n";
            cout << "Enter option: ";
            cin >> op;

            if(op == 1) {
                if(adminLogin()) adminMenu();
            } else if(op == 2) {
                adminSignup();
            }
        }
        else if(mainChoice == 2) {
            patientLogin();
        }

    } while(mainChoice != 3);

    system("cls");
    cout << "\nExiting System... Take Care!";

    return 0;
}

