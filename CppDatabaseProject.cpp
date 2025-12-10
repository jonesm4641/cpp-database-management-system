#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <algorithm>
#include <unordered_map>
#include <cassert>

using namespace std;

// =============================
// Project Team & Code Sections
// =============================
// Lead Developer: Marc Anthony Jones (Overall integration & structure)
// UI & Testing Lead: Salea Parker (Menu & usability testing, Internal Unit Tests)
// Error Handling & QA: Framber Todriguez (Input validation & error handling)
// Data Structure & Validation: Jonathan George (Database structure & validation)
// CRUD Operations (Update/Delete): Jackson Niyomugabo (Update & delete records)
// Project Coordinator & File I/O: Hajr (File handling & data persistence)

// =============================
// Data Structure & Validation (Jonathan George - Data Structure & Validation Specialist)
// =============================
struct Record {
    int id;
    string name;
    string email;
    vector<string> phoneNumbers; // List of phone numbers
};

// =============================
// Function Declarations
// =============================
void createRecord(unordered_map<int, Record>& records);
void readRecords(const unordered_map<int, Record>& records);
void updateRecord(unordered_map<int, Record>& records);
void deleteRecord(unordered_map<int, Record>& records);
void saveToFile(const unordered_map<int, Record>& records, const string& filename);
unordered_map<int, Record> loadFromFile(const string& filename);
void displayMenu();
void runTests(); // Internal test suite (Salea Parker)

// =============================
// File Handling (Hajr - Project Coordinator & File I/O Specialist)
// =============================
void saveToFile(const unordered_map<int, Record>& records, const string& filename) {
    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error opening file for writing!" << endl;
        return;
    }
    for (const auto& pair : records) {
        const Record& record = pair.second;
        outFile << record.id << "," << record.name << "," << record.email;
        for (const auto& phone : record.phoneNumbers) {
            outFile << "," << phone;
        }
        outFile << "\n";
    }
    outFile.close();
    cout << "Data successfully saved to " << filename << endl;
}

unordered_map<int, Record> loadFromFile(const string& filename) {
    unordered_map<int, Record> records;
    ifstream inFile(filename);
    if (!inFile) {
        cout << "No existing database found. A new one will be created." << endl;
        return records;
    }
    string line;
    while (getline(inFile, line)) {
        istringstream iss(line);
        string token;
        vector<string> fields;
        while (getline(iss, token, ',')) {
            fields.push_back(token);
        }
        if (fields.size() < 3) continue;
        Record record;
        record.id = stoi(fields[0]);
        record.name = fields[1];
        record.email = fields[2];
        for (size_t i = 3; i < fields.size(); ++i) {
            record.phoneNumbers.push_back(fields[i]);
        }
        records[record.id] = record;
    }
    inFile.close();
    return records;
}

// =============================
// CRUD Operations (Jackson Niyomugabo - CRUD Operations Specialist: Update and Delete)
// =============================
void createRecord(unordered_map<int, Record>& records) {
    Record newRecord;
    cout << "Enter ID: ";
    cin >> newRecord.id;
    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, newRecord.name);
    cout << "Enter Email: ";
    getline(cin, newRecord.email);
    int numPhones;
    cout << "Enter number of phone numbers: ";
    cin >> numPhones;
    cin.ignore();
    for (int i = 0; i < numPhones; ++i) {
        string phone;
        cout << "Enter phone number #" << i + 1 << ": ";
        getline(cin, phone);
        newRecord.phoneNumbers.push_back(phone);
    }
    records[newRecord.id] = newRecord;
    saveToFile(records, "database.csv");
}

void readRecords(const unordered_map<int, Record>& records) {
    if (records.empty()) {
        cout << "No records found!" << endl;
    }
    else {
        for (const auto& pair : records) {
            const Record& record = pair.second;
            cout << "ID: " << record.id << ", Name: " << record.name
                << ", Email: " << record.email << "\n";
            for (size_t i = 0; i < record.phoneNumbers.size(); ++i) {
                cout << "Phone " << i + 1 << ": " << record.phoneNumbers[i] << "\n";
            }
        }
    }
}

void updateRecord(unordered_map<int, Record>& records) {
    int id;
    cout << "Enter ID of record to update: ";
    cin >> id;
    cin.ignore();
    if (records.find(id) != records.end()) {
        cout << "Enter new Name: ";
        getline(cin, records[id].name);
        cout << "Enter new Email: ";
        getline(cin, records[id].email);
        saveToFile(records, "database.csv");
    }
    else {
        cout << "Record not found!" << endl;
    }
}

void deleteRecord(unordered_map<int, Record>& records) {
    int id;
    cout << "Enter ID of record to delete: ";
    cin >> id;
    if (records.erase(id)) {
        saveToFile(records, "database.csv");
        cout << "Record deleted successfully!" << endl;
    }
    else {
        cout << "Record not found!" << endl;
    }
}

// =============================
// Internal Testing Suite (Salea Parker - UI & Testing Lead)
// =============================
void runTests() {
    unordered_map<int, Record> testRecords;

    cout << "\nRunning Tests...\n";

    // Test Create
    testRecords[1] = { 1, "Justin Long", "justinlong@google.com", {"123-456-7890"} };
    testRecords[2] = { 2, "Michael Jackson", "michaelj@outlook.com", {"999-654-2570"} };
    assert(testRecords.size() == 2);
    cout << " Create Test Passed\n";

    // Test Read
    assert(testRecords[1].name == "Justin Long");
    assert(testRecords[2].email == "michaelj@outlook.com");
    cout << " Read Test Passed\n";

    // Test Update
    testRecords[2].name = "Mike Jackson";
    assert(testRecords[2].name == "Mike Jackson");
    cout << " Update Test Passed\n";

    // Test Delete
    testRecords.erase(1);
    assert(testRecords.size() == 1);
    cout << " Delete Test Passed\n";

    // Test File Handling (Save & Load) using actual database file
    testRecords[1] = { 1, "Justin Long", "justinlong@google.com", {"123-456-7890"} };
    saveToFile(testRecords, "database.csv");
    unordered_map<int, Record> loadedRecords = loadFromFile("database.csv");
    assert(loadedRecords.size() == 2);
    assert(loadedRecords[1].name == "Justin Long");
    cout << " File Handling Test Passed\n";

    cout << "All tests were successful!\n";
}

void displayMenu() {
    cout << "\n--- Menu ---\n";
    cout << "1. Create Record\n";
    cout << "2. View Records\n";
    cout << "3. Update Record\n";
    cout << "4. Delete Record\n";
    cout << "5. Run Tests (Internal)\n";
    cout << "6. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    unordered_map<int, Record> records = loadFromFile("database.csv");
    while (true) {
        displayMenu();
        int choice;
        cin >> choice;
        switch (choice) {
        case 1: createRecord(records); break;
        case 2: readRecords(records); break;
        case 3: updateRecord(records); break;
        case 4: deleteRecord(records); break;
        case 5: runTests(); break;
        case 6:
            saveToFile(records, "database.csv");
            cout << "Exiting program..." << endl;
            return 0;
        default: cout << "Invalid choice, please try again!" << endl;
        }
    }
}
