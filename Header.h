#pragma once

#include <iostream>
#include <string>
using namespace std;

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

extern GarbageReport reports[100];
extern Cleaner cleaners[50];

extern int reportCount;
extern int cleanerCount;

void adminMenu();
void displayReports();
void saveReports();
void loadReports();
