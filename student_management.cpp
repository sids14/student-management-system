#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <algorithm>

using namespace std;

const string FILE_NAME = "students.dat";

struct Student {
    int id;
    char name[50];
    float gpa;
    char course[50];
    int age;
};

// ─────────────────────────────────────────────
//  Utility
// ─────────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printHeader(const string& title) {
    cout << "\n";
    cout << "╔══════════════════════════════════════════════╗\n";
    cout << "║   STUDENT MANAGEMENT SYSTEM                  ║\n";
    cout << "╠══════════════════════════════════════════════╣\n";
    cout << "║  " << left << setw(44) << title << "║\n";
    cout << "╚══════════════════════════════════════════════╝\n\n";
}

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// ─────────────────────────────────────────────
//  File Helpers
// ─────────────────────────────────────────────
vector<Student> loadAll() {
    vector<Student> students;
    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) return students;
    Student s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student)))
        students.push_back(s);
    fin.close();
    return students;
}

void saveAll(const vector<Student>& students) {
    ofstream fout(FILE_NAME, ios::binary | ios::trunc);
    for (const auto& s : students)
        fout.write(reinterpret_cast<const char*>(&s), sizeof(Student));
    fout.close();
}

bool idExists(int id, const vector<Student>& students) {
    for (const auto& s : students)
        if (s.id == id) return true;
    return false;
}

// ─────────────────────────────────────────────
//  CRUD Operations
// ─────────────────────────────────────────────
void addStudent() {
    clearScreen();
    printHeader("ADD NEW STUDENT");

    vector<Student> students = loadAll();
    Student s;

    cout << "Enter Student ID     : ";
    cin >> s.id;

    if (idExists(s.id, students)) {
        cout << "\n[!] Student with ID " << s.id << " already exists!\n";
        pause();
        return;
    }

    cin.ignore();
    cout << "Enter Name           : ";
    cin.getline(s.name, 50);

    cout << "Enter Age            : ";
    cin >> s.age;
    cin.ignore();

    cout << "Enter Course/Major   : ";
    cin.getline(s.course, 50);

    cout << "Enter GPA (0.0-4.0)  : ";
    cin >> s.gpa;

    students.push_back(s);
    saveAll(students);

    cout << "\n[✓] Student added successfully!\n";
    pause();
}

void displayAll() {
    clearScreen();
    printHeader("ALL STUDENTS");

    vector<Student> students = loadAll();

    if (students.empty()) {
        cout << "  No student records found.\n";
        pause();
        return;
    }

    cout << left
         << setw(6)  << "ID"
         << setw(22) << "Name"
         << setw(5)  << "Age"
         << setw(20) << "Course"
         << setw(6)  << "GPA"
         << "\n";
    cout << string(59, '-') << "\n";

    for (const auto& s : students) {
        cout << left
             << setw(6)  << s.id
             << setw(22) << s.name
             << setw(5)  << s.age
             << setw(20) << s.course
             << setw(6)  << fixed << setprecision(2) << s.gpa
             << "\n";
    }

    cout << "\nTotal Records: " << students.size() << "\n";
    pause();
}

void searchStudent() {
    clearScreen();
    printHeader("SEARCH STUDENT");

    int id;
    cout << "Enter Student ID to search: ";
    cin >> id;

    vector<Student> students = loadAll();
    for (const auto& s : students) {
        if (s.id == id) {
            cout << "\n──────────────────────────────\n";
            cout << "  Student ID  : " << s.id     << "\n";
            cout << "  Name        : " << s.name   << "\n";
            cout << "  Age         : " << s.age    << "\n";
            cout << "  Course      : " << s.course << "\n";
            cout << "  GPA         : " << fixed << setprecision(2) << s.gpa << "\n";
            cout << "──────────────────────────────\n";
            pause();
            return;
        }
    }

    cout << "\n[!] Student with ID " << id << " not found.\n";
    pause();
}

void updateStudent() {
    clearScreen();
    printHeader("UPDATE STUDENT");

    int id;
    cout << "Enter Student ID to update: ";
    cin >> id;

    vector<Student> students = loadAll();
    for (auto& s : students) {
        if (s.id == id) {
            cin.ignore();
            cout << "\nLeave blank and press Enter to keep current value.\n\n";

            string input;

            cout << "Current Name [" << s.name << "]: ";
            getline(cin, input);
            if (!input.empty()) strncpy(s.name, input.c_str(), 49);

            cout << "Current Age  [" << s.age << "]: ";
            getline(cin, input);
            if (!input.empty()) s.age = stoi(input);

            cout << "Current Course [" << s.course << "]: ";
            getline(cin, input);
            if (!input.empty()) strncpy(s.course, input.c_str(), 49);

            cout << "Current GPA  [" << fixed << setprecision(2) << s.gpa << "]: ";
            getline(cin, input);
            if (!input.empty()) s.gpa = stof(input);

            saveAll(students);
            cout << "\n[✓] Student record updated successfully!\n";
            pause();
            return;
        }
    }

    cout << "\n[!] Student with ID " << id << " not found.\n";
    pause();
}

void deleteStudent() {
    clearScreen();
    printHeader("DELETE STUDENT");

    int id;
    cout << "Enter Student ID to delete: ";
    cin >> id;

    vector<Student> students = loadAll();
    auto it = remove_if(students.begin(), students.end(),
                        [id](const Student& s) { return s.id == id; });

    if (it == students.end()) {
        cout << "\n[!] Student with ID " << id << " not found.\n";
        pause();
        return;
    }

    char confirm;
    cout << "\n[!] Are you sure you want to delete student ID " << id << "? (y/n): ";
    cin >> confirm;

    if (tolower(confirm) == 'y') {
        students.erase(it, students.end());
        saveAll(students);
        cout << "\n[✓] Student deleted successfully!\n";
    } else {
        cout << "\n  Deletion cancelled.\n";
    }
    pause();
}

void displayTopStudents() {
    clearScreen();
    printHeader("TOP STUDENTS BY GPA");

    vector<Student> students = loadAll();
    if (students.empty()) {
        cout << "  No student records found.\n";
        pause();
        return;
    }

    sort(students.begin(), students.end(),
         [](const Student& a, const Student& b) { return a.gpa > b.gpa; });

    int count = min((int)students.size(), 5);
    cout << "Top " << count << " Students:\n\n";
    cout << left << setw(4) << "Rank" << setw(6) << "ID"
         << setw(22) << "Name" << setw(6) << "GPA" << "\n";
    cout << string(38, '-') << "\n";

    for (int i = 0; i < count; i++) {
        cout << left << setw(4) << (i + 1)
             << setw(6)  << students[i].id
             << setw(22) << students[i].name
             << fixed << setprecision(2) << students[i].gpa << "\n";
    }
    pause();
}

// ─────────────────────────────────────────────
//  Main Menu
// ─────────────────────────────────────────────
int main() {
    int choice;

    while (true) {
        clearScreen();
        printHeader("MAIN MENU");

        cout << "  [1]  Add Student\n";
        cout << "  [2]  Display All Students\n";
        cout << "  [3]  Search Student\n";
        cout << "  [4]  Update Student\n";
        cout << "  [5]  Delete Student\n";
        cout << "  [6]  Top Students by GPA\n";
        cout << "  [0]  Exit\n";
        cout << "\n  Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent();        break;
            case 2: displayAll();        break;
            case 3: searchStudent();     break;
            case 4: updateStudent();     break;
            case 5: deleteStudent();     break;
            case 6: displayTopStudents(); break;
            case 0:
                cout << "\n  Goodbye! Exiting...\n\n";
                return 0;
            default:
                cout << "\n[!] Invalid choice. Try again.\n";
                pause();
        }
    }

    return 0;
}
