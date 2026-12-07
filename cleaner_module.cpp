#include "cleanconnect.h"

// Function 1: Register a new cleaner
void registerCleaner() {

    if (cleanerCount >= 50) {
        cout << "\nCleaner storage is full!\n";
        return;
    }

    Cleaner *ptr = &cleaners[cleanerCount];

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


// Function 2: Check cleaner availability
void checkAvailability() {

    if (cleanerCount == 0) {
        cout << "\nNo cleaners registered yet!\n";
        return;
    }

    Cleaner *ptr = cleaners;

    cout << "\n====== CLEANER AVAILABILITY ======\n";

    for (int i = 0; i < cleanerCount; i++) {

        cout << "\nCleaner ID: " << ptr[i].cleanerID;
        cout << "\nName: " << ptr[i].name;
        cout << "\nLocation: " << ptr[i].location;

        if (ptr[i].isAvailable)
            cout << "\nStatus: Available\n";
        else
            cout << "\nStatus: Busy\n";
    }
}


// Function 3: Assign cleaner to garbage report
void assignCleaner() {

    if (reportCount == 0 || cleanerCount == 0) {
        cout << "\nNo reports or cleaners available!\n";
        return;
    }

    int id;

    cout << "\nEnter Garbage Report ID: ";
    cin >> id;

    GarbageReport *r = reports;
    Cleaner *c = cleaners;

    int reportIndex = -1;

    // Search for pending report
    for (int i = 0; i < reportCount; i++) {

        if (r[i].reportID == id &&
            r[i].status == "Pending") {

            reportIndex = i;
            break;
        }
    }

    if (reportIndex == -1) {
        cout << "\nPending report not found!\n";
        return;
    }

    // Find cleaner in the same location
    for (int i = 0; i < cleanerCount; i++) {

        if (c[i].isAvailable &&
            c[i].location == r[reportIndex].location) {

            r[reportIndex].assignedCleanerID =
                c[i].cleanerID;

            r[reportIndex].status = "Assigned";

            c[i].isAvailable = false;

            cout << "\n================================\n";
            cout << "       CLEANER ASSIGNED!\n";
            cout << "================================\n";

            cout << "Cleaner Name: " << c[i].name << endl;
            cout << "Cleaner ID: " << c[i].cleanerID << endl;
            cout << "Garbage Location: "
                 << r[reportIndex].location << endl;

            cout << "\nNotification sent to cleaner!\n";

            return;
        }
    }

    cout << "\nNo available cleaner found in this area!\n";
}


// Function 4: Complete cleaning job
void completeCleaning() {

    int id;

    cout << "\nEnter Garbage Report ID: ";
    cin >> id;

    GarbageReport *r = reports;
    Cleaner *c = cleaners;

    for (int i = 0; i < reportCount; i++) {

        if (r[i].reportID == id &&
            r[i].status == "Assigned") {

            r[i].status = "Completed";

            // Make cleaner available again
            for (int j = 0; j < cleanerCount; j++) {

                if (c[j].cleanerID ==
                    r[i].assignedCleanerID) {

                    c[j].isAvailable = true;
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
