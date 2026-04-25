#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <algorithm>

using namespace std;

// ─────────────────────────────────────────────
//  Student Structure
// ─────────────────────────────────────────────
struct Student {
    int    id;
    string name;
    int    age;
    string course;
    float  gpa;
};

const string FILE_NAME = "students.dat";

// ─────────────────────────────────────────────
//  Utility: Read ALL records from file
// ─────────────────────────────────────────────
vector<Student> loadAll() {
    vector<Student> list;
    ifstream fin(FILE_NAME);
    if (!fin.is_open()) return list;

    Student s;
    while (fin >> s.id) {
        fin.ignore();
        getline(fin, s.name);
        fin >> s.age;
        fin.ignore();
        getline(fin, s.course);
        fin >> s.gpa;
        fin.ignore();
        list.push_back(s);
    }
    fin.close();
    return list;
}

// ─────────────────────────────────────────────
//  Utility: Write ALL records to file
// ─────────────────────────────────────────────
void saveAll(const vector<Student>& list) {
    ofstream fout(FILE_NAME);
    for (const auto& s : list) {
        fout << s.id   << "\n"
             << s.name << "\n"
             << s.age  << "\n"
             << s.course << "\n"
             << fixed << setprecision(2) << s.gpa << "\n";
    }
    fout.close();
}

// ─────────────────────────────────────────────
//  Utility: Print a single student row
// ─────────────────────────────────────────────
void printHeader() {
    cout << "\n"
         << left
         << setw(6)  << "ID"
         << setw(20) << "Name"
         << setw(5)  << "Age"
         << setw(20) << "Course"
         << setw(5)  << "GPA"
         << "\n"
         << string(56, '-') << "\n";
}

void printRow(const Student& s) {
    cout << left
         << setw(6)  << s.id
         << setw(20) << s.name
         << setw(5)  << s.age
         << setw(20) << s.course
         << fixed << setprecision(2) << s.gpa
         << "\n";
}

// ─────────────────────────────────────────────
//  1. ADD Student
// ─────────────────────────────────────────────
void addStudent() {
    vector<Student> list = loadAll();

    Student s;
    cout << "\n--- Add New Student ---\n";

    // Auto-generate ID
    s.id = list.empty() ? 1 : list.back().id + 1;
    cout << "Auto-assigned ID: " << s.id << "\n";

    cout << "Enter Name   : "; cin.ignore(); getline(cin, s.name);
    cout << "Enter Age    : "; cin >> s.age;
    cout << "Enter Course : "; cin.ignore(); getline(cin, s.course);
    cout << "Enter GPA    : "; cin >> s.gpa;

    list.push_back(s);
    saveAll(list);

    cout << "\n✔ Student added successfully!\n";
}

// ─────────────────────────────────────────────
//  2. DISPLAY All Students
// ─────────────────────────────────────────────
void displayAll() {
    vector<Student> list = loadAll();

    if (list.empty()) {
        cout << "\nNo records found.\n";
        return;
    }

    printHeader();
    for (const auto& s : list)
        printRow(s);
    cout << "\nTotal records: " << list.size() << "\n";
}

// ─────────────────────────────────────────────
//  3. SEARCH Student by ID
// ─────────────────────────────────────────────
void searchStudent() {
    int id;
    cout << "\nEnter Student ID to search: "; cin >> id;

    vector<Student> list = loadAll();
    for (const auto& s : list) {
        if (s.id == id) {
            printHeader();
            printRow(s);
            return;
        }
    }
    cout << "\nStudent with ID " << id << " not found.\n";
}

// ─────────────────────────────────────────────
//  4. UPDATE Student
// ─────────────────────────────────────────────
void updateStudent() {
    int id;
    cout << "\nEnter Student ID to update: "; cin >> id;

    vector<Student> list = loadAll();
    bool found = false;

    for (auto& s : list) {
        if (s.id == id) {
            found = true;
            cout << "Leave blank and press Enter to keep existing value.\n\n";

            string tmp;
            cin.ignore();

            cout << "Current Name   [" << s.name   << "]: ";
            getline(cin, tmp);
            if (!tmp.empty()) s.name = tmp;

            cout << "Current Age    [" << s.age    << "]: ";
            getline(cin, tmp);
            if (!tmp.empty()) s.age = stoi(tmp);

            cout << "Current Course [" << s.course << "]: ";
            getline(cin, tmp);
            if (!tmp.empty()) s.course = tmp;

            cout << "Current GPA    [" << s.gpa    << "]: ";
            getline(cin, tmp);
            if (!tmp.empty()) s.gpa = stof(tmp);

            break;
        }
    }

    if (found) {
        saveAll(list);
        cout << "\n✔ Student updated successfully!\n";
    } else {
        cout << "\nStudent with ID " << id << " not found.\n";
    }
}

// ─────────────────────────────────────────────
//  5. DELETE Student
// ─────────────────────────────────────────────
void deleteStudent() {
    int id;
    cout << "\nEnter Student ID to delete: "; cin >> id;

    vector<Student> list = loadAll();
    size_t before = list.size();

    list.erase(remove_if(list.begin(), list.end(),
                         [id](const Student& s){ return s.id == id; }),
               list.end());

    if (list.size() < before) {
        saveAll(list);
        cout << "\n✔ Student deleted successfully!\n";
    } else {
        cout << "\nStudent with ID " << id << " not found.\n";
    }
}

// ─────────────────────────────────────────────
//  Menu
// ─────────────────────────────────────────────
void showMenu() {
    cout << "\n╔══════════════════════════════╗\n";
    cout << "║   STUDENT MANAGEMENT SYSTEM  ║\n";
    cout << "╠══════════════════════════════╣\n";
    cout << "║  1. Add Student              ║\n";
    cout << "║  2. Display All Students     ║\n";
    cout << "║  3. Search Student           ║\n";
    cout << "║  4. Update Student           ║\n";
    cout << "║  5. Delete Student           ║\n";
    cout << "║  6. Exit                     ║\n";
    cout << "╚══════════════════════════════╝\n";
    cout << "Enter your choice: ";
}

// ─────────────────────────────────────────────
//  Main
// ─────────────────────────────────────────────
int main() {
    int choice;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: addStudent();    break;
            case 2: displayAll();    break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "\nGoodbye!\n"; break;
            default: cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
