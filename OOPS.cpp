#include <iostream>
#include <fstream>
#include <string>
using namespace std;
class Exam : public Assessment {
    string examDate;

public:
    Exam(string date) : Assessment(100) {
        examDate = date;
    }
};

class Assignment : public Assessment {
    string submissionDate;

public:
    Assignment(string date) : Assessment(100) {
        submissionDate = date;
    }
};

class Course {
public:
    string courseName;
    string courseCode;
    int credit;

    Course(string name = "", string code = "", int c = 0) {
        courseName = name;
        courseCode = code;
        credit = c;
    }
};

class Result {
public:
    int marks[10];
    string courseCode[10];
    int count;

    Result() {
        count = 0;
    }

    void addMark(string code, int mark) {
        courseCode[count] = code;
        marks[count] = mark;
        count++;
    }

    int totalMarks() {
        int sum = 0;
        for (int i = 0; i < count; i++)
            sum += marks[i];
        return sum;
    }

    char calculateGrade(float percentage) {
        if (percentage >= 90) return 'A';
        else if (percentage >= 75) return 'B';
        else if (percentage >= 60) return 'C';
        else if (percentage >= 40) return 'D';
        else return 'F';
    }
};


class Student {
public:
    string name;
    int id;
    Result result;

    Student(string n = "", int i = 0) {
        name = n;
        id = i;
    }

    void display() {
        cout << "\nName: " << name;
        cout << "\nID: " << id;
        cout << "\nMarks:\n";
        for (int i = 0; i < result.count; i++) {
            cout << "  " << result.courseCode[i]
                 << " : " << result.marks[i] << endl;
        }
    }
};

void saveToFile(Student s) {
    ofstream file("students.txt", ios::app);
    file << s.id << " " << s.name << endl;
    for (int i = 0; i < s.result.count; i++) {
        file << s.result.courseCode[i] << " "
             << s.result.marks[i] << endl;
    }
    file << "-----" << endl;
    file.close();
}

int main() {
    int choice;
    Student students[5];
    int studentCount = 0;

    while (true) {
        cout << "\n--- STUDENT RESULT MANAGEMENT SYSTEM ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Save & Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string name;
            int id;
            int n;

            cout << "Enter Student Name: ";
            cin >> name;
            cout << "Enter Student ID: ";
            cin >> id;

            Student s(name, id);
            Exam exam("10-12-2025");

            cout << "Enter number of courses: ";
            cin >> n;

            for (int i = 0; i < n; i++) {
                string code;
                int mark;
                cout << "Enter course code: ";
                cin >> code;
                cout << "Enter marks: ";
                cin >> mark;
                s.result.addMark(code, mark);
            }

            int total = s.result.totalMarks();
            float percentage = exam.calculatePercentage(total / n);
            char grade = s.result.calculateGrade(percentage);

            cout << "\nTotal Marks: " << total;
            cout << "\nPercentage: " << percentage << "%";
            cout << "\nGrade: " << grade << endl;

            students[studentCount++] = s;
        }

        else if (choice == 2) {
            for (int i = 0; i < studentCount; i++) {
                students[i].display();
            }
        }

        else if (choice == 3) {
            for (int i = 0; i < studentCount; i++) {
                saveToFile(students[i]);
            }
            cout << "\nData saved successfully.\n";
            break;
        }

        else {
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}

