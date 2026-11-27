#include <iostream>
#include <fstream>
#include <limits>
#include <vector>
#include <string>
using namespace std;

struct EndOfInput {};   // graceful EOF instead of an infinite input loop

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
    while (true) {
        if (cin >> x) break;
        if (cin.eof()) throw EndOfInput{};
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Numbers only: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    while (true) {
        if (!getline(cin, value)) {
            if (cin.eof()) throw EndOfInput{};
            cin.clear();
            continue;
        }
        if (!value.empty()) return value;
        cout << "Input cannot be empty: ";
    }
}

int findIndex(int id) {
    for (int i = 0; i < static_cast<int>(students.size()); i++)
        if (students[i].id == id) return i;
    return -1;
}

void loadStudents() {
    ifstream in(FILE_NAME);
    if (!in) return;                       // first run: nothing to load
    Student s;
    while (in >> s.id) {
        if (!in.ignore(numeric_limits<streamsize>::max(), '\n')) break;
        if (!getline(in, s.name) || !getline(in, s.course)) break;
        if (s.name.empty() || s.course.empty()) continue;
        if (findIndex(s.id) != -1) continue;  // skip duplicate IDs from a bad file
        students.push_back(s);
    }
}

void saveStudents() {
    ofstream out(FILE_NAME, ios::trunc);
    if (!out) {
        cerr << "Warning: could not write " << FILE_NAME << "\n";
        return;
    }
    for (const Student& s : students) {
        if (!(out << s.id << '\n' << s.name << '\n' << s.course << '\n')) {
            cerr << "Warning: failed while writing " << FILE_NAME << "\n";
            return;
        }
    }
}

void enrollStudent() {
    Student s;
    s.id = readInt("ID: ");
    if (s.id <= 0) {
        cout << "ID must be a positive number.\n";
        return;
    }
    if (findIndex(s.id) != -1) {
        cout << "That ID is already enrolled.\n";
        return;
    }
    s.name = readLine("Name: ");
    s.course = readLine("Course: ");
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
    try {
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
    } catch (const EndOfInput&) {
        cout << "\nEnd of input. Goodbye!\n";
    }
    return 0;
}
