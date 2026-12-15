# Student Enrollment System

A simple console program in C++ to enroll, list, search and remove students. Data is saved in a text file, so it is still there when you reopen the program.

By **Aun Haider Niazi**, BS Information Engineering Technology, Foundation University Islamabad.

![Enrolling a student](docs/screenshot.png)

## Features
- Enroll a student (ID, name, course)
- List all students
- Search a student by ID
- Remove a student
- Saves and loads data from `students.txt`

## How to run

```
g++ main.cpp -o enrollment
./enrollment
```

On Windows, run `enrollment.exe`.

## Example output

```
=== Student Enrollment System ===
    Developed by Aun Haider Niazi

1. Enroll student
2. List students
3. Search by ID
4. Remove student
5. Exit
Choose: 1
ID: 101
Name: Ali Khan
Course: Computer Science
Student enrolled.

Choose: 2
#101  Ali Khan  -  Computer Science
```

## What I learned
- Using `struct` and `vector` to store records
- Reading and writing files with `ifstream` and `ofstream`
- Building a menu with `switch` and functions
- Checking user input so the program does not crash

## License

MIT License. See [LICENSE](LICENSE).
