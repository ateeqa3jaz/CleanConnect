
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

// ==================== ARRAYS ====================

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

// ==================== USER MODULE ====================

// Function to report garbage
void reportGarbage() {
    if (reportCount >= 100) {
        cout << "\nReport storage is full!\n";
        return;
    }

    GarbageReport* ptr = &reports[reportCount];

    ptr->reportID = reportCount + 1;
    ptr->assignedCleanerID = -1;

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

// Function to display all reports
void displayReports() {
    if (reportCount == 0) {
        cout << "\nNo garbage reports available.\n";
        return;
    }

    for (int i = 0; i < reportCount; i++) {
        cout << "\n----------------------\n";
        cout << "Report ID: " << reports[i].reportID << endl;
        cout << "Location: " << reports[i].location << endl;
        cout << "Waste: " << reports[i].wasteType << endl;
        cout << "Severity: " << reports[i].severity << endl;
        cout << "Status: " << reports[i].status << endl;

        if (reports[i].assignedCleanerID != -1)
            cout << "Assigned Cleaner ID: "
            << reports[i].assignedCleanerID << endl;
    }
}

// ==================== ADMIN MODULE ====================

void adminMenu() {
    int choice;

    do {
        cout << "\n===== ADMINISTRATION MENU =====\n";
        cout << "1. View All Reports\n";
        cout << "2. View Pending Reports\n";
        cout << "3. View Assigned Reports\n";
        cout << "4. View Completed Reports\n";
        cout << "5. View Statistics\n";
        cout << "6. Back to Main Menu\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            displayReports();
        }
        else if (choice >= 2 && choice <= 4) {
            string requiredStatus;

            if (choice == 2)
                requiredStatus = "Pending";
            else if (choice == 3)
                requiredStatus = "Assigned";
            else
                requiredStatus = "Completed";

            cout << "\n===== " << requiredStatus
                << " REPORTS =====\n";

            bool found = false;

            for (int i = 0; i < reportCount; i++) {
                if (reports[i].status == requiredStatus) {
                    cout << "\nReport ID: " << reports[i].reportID;
                    cout << "\nLocation: " << reports[i].location;
                    cout << "\nWaste: " << reports[i].wasteType;
                    cout << "\nStatus: " << reports[i].status << endl;
                    found = true;
                }
            }

            if (!found)
                cout << "No reports found!\n";
        }
        else if (choice == 5) {
            int pending = 0, assigned = 0, completed = 0;

            for (int i = 0; i < reportCount; i++) {
                if (reports[i].status == "Pending")
                    pending++;
                else if (reports[i].status == "Assigned")
                    assigned++;
                else if (reports[i].status == "Completed")
                    completed++;
            }

            cout << "\nTotal Reports: " << reportCount;
            cout << "\nPending: " << pending;
            cout << "\nAssigned: " << assigned;
            cout << "\nCompleted: " << completed << endl;
        }
        else if (choice != 6) {
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);
}

// ==================== CLEANER MODULE ====================

// Function to register a cleaner
void registerCleaner() {
    if (cleanerCount >= 50) {
        cout << "\nCleaner storage is full!\n";
        return;
    }

    Cleaner* ptr = &cleaners[cleanerCount];

    ptr->cleanerID = cleanerCount + 1;

    cout << "\nEnter cleaner name: ";
    getline(cin >> ws, ptr->name);

    cout << "Enter cleaner location/area: ";
    getline(cin >> ws, ptr->location);

    ptr->isAvailable = true;

    cleanerCount++;

    cout << "\nCleaner registered successfully!\n";
    cout << "Cleaner ID: " << ptr->cleanerID << endl;
}

// Function to check cleaner availability
void checkAvailability() {
    if (cleanerCount == 0) {
        cout << "\nNo cleaners registered yet!\n";
        return;
    }

    cout << "\n====== CLEANER AVAILABILITY ======\n";

    for (int i = 0; i < cleanerCount; i++) {
        cout << "\nCleaner ID: " << cleaners[i].cleanerID;
        cout << "\nName: " << cleaners[i].name;
        cout << "\nLocation: " << cleaners[i].location;

        if (cleaners[i].isAvailable)
            cout << "\nStatus: Available\n";
        else
            cout << "\nStatus: Busy\n";
    }
}

// Function to assign cleaner to a garbage report
void assignCleaner() {
    if (reportCount == 0 || cleanerCount == 0) {
        cout << "\nNo reports or cleaners available!\n";
        return;
    }

    int id;

    cout << "\nEnter Garbage Report ID: ";
    cin >> id;

    int reportIndex = -1;

    for (int i = 0; i < reportCount; i++) {
        if (reports[i].reportID == id &&
            reports[i].status == "Pending") {
            reportIndex = i;
            break;
        }
    }

    if (reportIndex == -1) {
        cout << "\nPending report not found!\n";
        return;
    }

    for (int i = 0; i < cleanerCount; i++) {
        if (cleaners[i].isAvailable &&
            cleaners[i].location == reports[reportIndex].location) {

            reports[reportIndex].assignedCleanerID =
                cleaners[i].cleanerID;

            reports[reportIndex].status = "Assigned";
            cleaners[i].isAvailable = false;

            cout << "\n================================\n";
            cout << "       CLEANER ASSIGNED!\n";
            cout << "================================\n";

            cout << "Cleaner Name: " << cleaners[i].name << endl;
            cout << "Cleaner ID: " << cleaners[i].cleanerID << endl;
            cout << "Garbage Location: "
                << reports[reportIndex].location << endl;

            cout << "\nNotification sent to cleaner!\n";
            return;
        }
    }

    cout << "\nNo available cleaner found in this area!\n";
}

// Function to complete cleaning job
void completeCleaning() {
    int id;

    cout << "\nEnter Garbage Report ID: ";
    cin >> id;

    for (int i = 0; i < reportCount; i++) {
        if (reports[i].reportID == id &&
            reports[i].status == "Assigned") {

            reports[i].status = "Completed";

            for (int j = 0; j < cleanerCount; j++) {
                if (cleaners[j].cleanerID ==
                    reports[i].assignedCleanerID) {

                    cleaners[j].isAvailable = true;
                    break;
                }
            }

            cout << "\nCleaning completed successfully!\n";
            cout << "Report ID: " << id << endl;
            return;
        }
    }

    cout << "\nNo assigned cleaning job found!\n";
}

// Cleaner menu
void cleanerMenu() {
    int choice;

    do {
        cout << "\n======= CLEANER MENU =======\n";
        cout << "1. Register Cleaner\n";
        cout << "2. Check Cleaner Availability\n";
        cout << "3. Assign Cleaner to Report\n";
        cout << "4. Complete Cleaning Job\n";
        cout << "5. Back to Main Menu\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            registerCleaner();
            break;
        case 2:
            checkAvailability();
            break;
        case 3:
            assignCleaner();
            break;
        case 4:
            completeCleaning();
            break;
        case 5:
            break;
        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 5);
}

// ==================== MAIN FUNCTION ====================

int main() {
    int choice;

    do {
        cout << "\n============================\n";
        cout << "       CLEANCONNECT\n";
        cout << "============================\n";

        cout << "1. Report Garbage\n";
        cout << "2. View Garbage Reports\n";
        cout << "3. Administration\n";
        cout << "4. Cleaner Menu\n";
        cout << "5. Exit\n";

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

        case 4:
            cleanerMenu();
            break;

        case 5:
            cout << "\nThank you for using CleanConnect!\n";
            break;

        default:
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}

