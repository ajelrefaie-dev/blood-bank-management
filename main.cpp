#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

struct Donor {
    int id;
    string name;
    int age;
    string bloodType;
    string phone;
};

struct BloodRequest {
    int id;
    string patientName;
    string bloodType;
    int units;
};

const int MAX_DONORS = 100;
const int MAX_REQUESTS = 100;
const string TYPES[8] = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};

Donor donors[MAX_DONORS];
BloodRequest requests[MAX_REQUESTS];
int donorCount = 0, requestCount = 0, nextDonorId = 1, nextRequestId = 1;
int inventory[8] = {0};

int typeIndex(const string& type) {
    for (int i = 0; i < 8; ++i) if (TYPES[i] == type) return i;
    return -1;
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void addDonor() {
    if (donorCount == MAX_DONORS) { cout << "Donor storage is full.\n"; return; }
    Donor d;
    d.id = nextDonorId++;
    cout << "Donor name: "; getline(cin, d.name);
    cout << "Age: "; cin >> d.age; clearInput();
    cout << "Blood type (A+, A-, B+, B-, AB+, AB-, O+, O-): "; getline(cin, d.bloodType);
    if (typeIndex(d.bloodType) == -1) { cout << "Invalid blood type. Donor not added.\n"; return; }
    cout << "Phone: "; getline(cin, d.phone);
    if (d.name.empty() || d.age < 18 || d.age > 65) {
        cout << "Invalid donor details. Age must be between 18 and 65.\n"; return;
    }
    donors[donorCount++] = d;
    cout << "Donor added with ID " << d.id << ".\n";
}

void listDonors() {
    if (!donorCount) { cout << "No donors registered yet.\n"; return; }
    cout << left << setw(6) << "ID" << setw(22) << "Name" << setw(8) << "Age"
         << setw(8) << "Blood" << "Phone\n";
    for (int i = 0; i < donorCount; ++i)
        cout << setw(6) << donors[i].id << setw(22) << donors[i].name
             << setw(8) << donors[i].age << setw(8) << donors[i].bloodType
             << donors[i].phone << '\n';
}

void addInventory() {
    string type; int units;
    cout << "Blood type: "; getline(cin, type);
    int index = typeIndex(type);
    if (index == -1) { cout << "Invalid blood type.\n"; return; }
    cout << "Units to add: "; cin >> units; clearInput();
    if (units <= 0) { cout << "Units must be positive.\n"; return; }
    inventory[index] += units;
    cout << "Inventory updated.\n";
}

void showInventory() {
    cout << "\nBLOOD INVENTORY\n";
    for (int i = 0; i < 8; ++i) cout << setw(4) << TYPES[i] << ": " << inventory[i] << " unit(s)\n";
}

void makeRequest() {
    if (requestCount == MAX_REQUESTS) { cout << "Request storage is full.\n"; return; }
    BloodRequest r;
    r.id = nextRequestId++;
    cout << "Patient name: "; getline(cin, r.patientName);
    cout << "Required blood type: "; getline(cin, r.bloodType);
    int index = typeIndex(r.bloodType);
    if (index == -1) { cout << "Invalid blood type.\n"; return; }
    cout << "Number of units: "; cin >> r.units; clearInput();
    if (r.units <= 0) { cout << "Units must be positive.\n"; return; }
    if (inventory[index] < r.units) {
        cout << "Request cannot be fulfilled: insufficient inventory.\n"; return;
    }
    inventory[index] -= r.units;
    requests[requestCount++] = r;
    cout << "Request approved. Request ID: " << r.id << ".\n";
}

void listRequests() {
    if (!requestCount) { cout << "No approved requests yet.\n"; return; }
    for (int i = 0; i < requestCount; ++i)
        cout << "#" << requests[i].id << " | " << requests[i].patientName
             << " | " << requests[i].bloodType << " | " << requests[i].units << " unit(s)\n";
}

int main() {
    int choice;
    do {
        cout << "\n========== BLOOD BANK MANAGEMENT ==========";
        cout << "\n1. Add donor\n2. View donors\n3. Add blood units";
        cout << "\n4. View inventory\n5. Create blood request\n6. View requests\n0. Exit\nChoice: ";
        if (!(cin >> choice)) { clearInput(); cout << "Enter a number.\n"; continue; }
        clearInput();
        switch (choice) {
            case 1: addDonor(); break;
            case 2: listDonors(); break;
            case 3: addInventory(); break;
            case 4: showInventory(); break;
            case 5: makeRequest(); break;
            case 6: listRequests(); break;
            case 0: cout << "Goodbye.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}
