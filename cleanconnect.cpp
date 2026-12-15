#include "Header.h"
#include <iostream>
#include <string>
using namespace std;
// ==================== STRUCTURES ====================

struct GarbageReport {
    int reportID;
    string location;
    string wasteType;
    int severity;
    string status;
    int assignedCleanerID;
};

struct Cleaner {
    int cleanerID;
    string name;
    string location;
    bool isAvailable;
};
// Arrays to store information
GarbageReport reports[100];
Cleaner cleaners[50];

int reportCount = 0;
int cleanerCount = 0;
// ==================== FUNCTION DECLARATIONS ====================

void reportGarbage();
void displayReports();
void adminMenu();
void cleanerMenu();
void registerCleaner();
void checkAvailability();
void assignCleaner();
void completeCleaning();


// Function to report garbage
void reportGarbage() {

    if (reportCount >= 100) {
        cout << "Report storage is full!\n";
        return;
    }

    GarbageReport* ptr = &reports[reportCount];

    ptr->reportID = reportCount + 1;

    cout << "\nEnter garbage location: ";
    getline(cin >> ws, ptr->location);

    cout << "\nSelect waste type:\n";
    cout << "1. Wet Waste\n";
    cout << "2. Dry Waste\n";
    cout << "3. Mixed Waste\n";
    cout << "Choice: ";

    int choice;
    cin >> choice;

    if (choice == 1)
        ptr->wasteType = "Wet";
    else if (choice == 2)
        ptr->wasteType = "Dry";
    else if (choice == 3)
        ptr->wasteType = "Mixed";
    else {
        cout << "Invalid waste type!\n";
        return;
    }

    cout << "\nSelect severity (1-Low, 2-Medium, 3-High): ";
    cin >> ptr->severity;

    if (ptr->severity < 1 || ptr->severity > 3) {
        cout << "Invalid severity!\n";
        return;
    }

    ptr->status = "Pending";

    reportCount++;
cout << "\nGarbage report submitted successfully!\n";
    void loadReports() {
    ifstream file("reports.txt");

    if (!file) {
        cout << "No previous reports found.\n";
        return;
    }

    while (reportCount < 100 &&
           file >> reports[reportCount].reportID) {

        file.ignore(10000, '\n');

        getline(file, reports[reportCount].location);
        getline(file, reports[reportCount].wasteType);

        file >> reports[reportCount].severity;
        file.ignore(10000, '\n');

        getline(file, reports[reportCount].status);

        file >> reports[reportCount].assignedCleanerID;
        file.ignore(10000, '\n');

        reportCount++;
    }

    cout << "Reports loaded successfully!\n";
}
    cout << "Report ID: " << ptr->reportID << endl;
}

// Function to display reports
void displayReports() {

    if (reportCount == 0) {
        cout << "\nNo garbage reports available.\n";
        return;
    }

    GarbageReport* ptr = reports;

    for (int i = 0; i < reportCount; i++) {

        cout << "\n----------------------\n";
        cout << "Report ID: " << ptr[i].reportID << endl;
        cout << "Location: " << ptr[i].location << endl;
        cout << "Waste: " << ptr[i].wasteType << endl;
        cout << "Severity: " << ptr[i].severity << endl;
        cout << "Status: " << ptr[i].status << endl;
    }
}

// Main menu
int main() {

    int choice;

    do {
        cout << "\n============================\n";
        cout << "       CLEANCONNECT\n";
        cout << "============================\n";

        cout << "1. Report Garbage\n";
        cout << "2. View Garbage Reports\n";
        cout << "3. Administration\n";
        cout << "4. Exit\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            reportGarbage();
            break;

        case 2:
            displayReports();
            break;

        case 3:
            adminMenu();
            break;

        case 4;
            cout << "Thank you for using CleanConnect!\n";

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}
