#include <iostream>
#include <string>
using namespace std;

// This is Structure for garbage reports
struct GarbageReport {
    int reportID;
    string location;
    string wasteType;
    int severity;
    string status;
};

// This is Structure for cleaners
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
        cout << "3. Exit\n";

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
            cout << "Thank you for using CleanConnect!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 3);

    return 0;
}
