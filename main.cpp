#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

struct Student {
    int roll;
    string name;
    string course;
};

void addStudent() {
    Student s;

    cout << "\nEnter Roll Number: ";
    cin >> s.roll;
    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, s.name);

    cout << "Enter Course: ";
    getline(cin, s.course);

    ofstream file("students.txt", ios::app);
    file << s.roll << "|" << s.name << "|" << s.course << "\n";
    file.close();

    cout << "\nStudent added successfully!\n";
}

void displayStudents() {
    ifstream file("students.txt");
    string line;
    bool found = false;

    cout << "\n--- Student Records ---\n";

    while (getline(file, line)) {
        stringstream ss(line);
        string roll, name, course;

        getline(ss, roll, '|');
        getline(ss, name, '|');
        getline(ss, course, '|');

        cout << "\nRoll Number: " << roll;
        cout << "\nName: " << name;
        cout << "\nCourse: " << course << "\n";

        found = true;
    }

    if (!found)
        cout << "No records found.\n";

    file.close();
}

void searchStudent() {
    int roll;
    string line;
    bool found = false;

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    ifstream file("students.txt");

    while (getline(file, line)) {
        stringstream ss(line);
        string r, name, course;

        getline(ss, r, '|');
        getline(ss, name, '|');
        getline(ss, course, '|');

        if (stoi(r) == roll) {
            cout << "\nStudent Found!";
            cout << "\nName: " << name;
            cout << "\nCourse: " << course << "\n";
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\nStudent not found.\n";

    file.close();
}

void deleteStudent() {
    int roll;
    string line;
    bool found = false;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while (getline(file, line)) {
        stringstream ss(line);
        string r, name, course;

        getline(ss, r, '|');

        if (stoi(r) == roll) {
            found = true;
            continue;
        }

        temp << line << "\n";
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\nRecord deleted successfully!\n";
    else
        cout << "\nStudent not found.\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Delete Student";
        cout << "\n5. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: cout << "\nThank you!\n"; break;
            default: cout << "\nInvalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}