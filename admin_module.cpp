#include "Header.h"


// Administration Menu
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