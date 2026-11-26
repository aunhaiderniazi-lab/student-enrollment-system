#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

struct Student {
    int id;
    string name;
    string course;
};

vector<Student> students;
const string FILE_NAME = "students.txt";

int readInt(const string& prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Numbers only: ";
    }
    cin.ignore(1000, '\n');
    return x;
}

int findIndex(int id) {
    for (int i = 0; i < students.size(); i++)
        if (students[i].id == id) return i;
    return -1;
}

void loadStudents() {
    ifstream in(FILE_NAME);
    Student s;
    while (in >> s.id) {
        in.ignore();
        getline(in, s.name);
        getline(in, s.course);
        students.push_back(s);
    }
}

void saveStudents() {
    ofstream out(FILE_NAME);
    for (const Student& s : students)
        out << s.id << "\n" << s.name << "\n" << s.course << "\n";
}

void enrollStudent() {
    Student s;
    s.id = readInt("ID: ");
    if (findIndex(s.id) != -1) {
        cout << "That ID is already enrolled.\n";
        return;
    }
    cout << "Name: ";
    getline(cin, s.name);
    cout << "Course: ";
    getline(cin, s.course);
    students.push_back(s);
    saveStudents();
    cout << "Student enrolled.\n";
}

void listStudents() {
    if (students.empty()) {
        cout << "No students yet.\n";
        return;
    }
    for (const Student& s : students)
        cout << "#" << s.id << "  " << s.name << "  -  " << s.course << "\n";
}

void searchStudent() {
    int i = findIndex(readInt("ID to search: "));
    if (i == -1) cout << "Not found.\n";
    else cout << "#" << students[i].id << "  " << students[i].name
              << "  -  " << students[i].course << "\n";
}

void removeStudent() {
    int i = findIndex(readInt("ID to remove: "));
    if (i == -1) {
        cout << "Not found.\n";
        return;
    }
    students.erase(students.begin() + i);
    saveStudents();
    cout << "Student removed.\n";
}

int main() {
    loadStudents();
    int choice = 0;
    while (choice != 5) {
        cout << "\n=== Student Enrollment System ===\n"
             << "    Developed by Aun Haider Niazi\n\n"
             << "1. Enroll student\n"
             << "2. List students\n"
             << "3. Search by ID\n"
             << "4. Remove student\n"
             << "5. Exit\n";
        choice = readInt("Choose: ");
        switch (choice) {
            case 1: enrollStudent(); break;
            case 2: listStudents();  break;
            case 3: searchStudent(); break;
            case 4: removeStudent(); break;
            case 5: cout << "Goodbye!\n"; break;
            default: cout << "Pick 1 to 5.\n";
        }
    }
    return 0;
}
