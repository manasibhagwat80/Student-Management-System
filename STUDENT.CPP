#include <iostream.h>
#include <fstream.h>
#include <conio.h>
#include <stdio.h>
#include <string.h>

#define FILE_NAME "students.txt"

struct Student
{
    int rollNo;
    char name[50];
    int age;
    char course[50];
    float marks;
};

void addStudent()
{
    Student student;
    Student temp;
    int found = 0;
    char line[200];

    cout << "\nEnter roll number: ";
    cin >> student.rollNo;

    ifstream checkFile(FILE_NAME, ios::in);

    while (checkFile.getline(line, 200))
    {
        sscanf(line, "%d,", &temp.rollNo);
        if (temp.rollNo == student.rollNo)
        {
            found = 1;
            break;
        }
    }

    checkFile.close();

    if (found)
    {
        cout << "\nRoll number already exists.";
        return;
    }

    cin.ignore();

    cout << "Enter student name: ";
    cin.getline(student.name, 50);

    cout << "Enter age: ";
    cin >> student.age;

    cin.ignore();

    cout << "Enter course: ";
    cin.getline(student.course, 50);

    cout << "Enter marks: ";
    cin >> student.marks;

    ofstream file(FILE_NAME, ios::app);

    if (!file)
    {
        cout << "\nFile cannot be opened.";
        return;
    }

    file << student.rollNo << ",";
    file << student.name << ",";
    file << student.age << ",";
    file << student.course << ",";
    file << student.marks << "\n";
    
    file.close();

    cout << "\nStudent added successfully.";
}

void displayStudents()
{
    Student student;
    char line[200];
    int found = 0;

    ifstream file(FILE_NAME, ios::in);

    if (!file)
    {
        cout << "\nNo student records found.";
        return;
    }

    cout << "\n\n------------- STUDENT RECORDS -------------\n";
    cout << "Roll No\tName\t\tAge\tCourse\t\tMarks\n";
    cout << "--------------------------------------------\n";

    while (file.getline(line, 200))
    {
        sscanf(line, "%d,%[^,],%d,%[^,],%f", 
               &student.rollNo, student.name, &student.age, student.course, &student.marks);
        
        cout << student.rollNo << "\t";
        cout << student.name << "\t\t";
        cout << student.age << "\t";
        cout << student.course << "\t\t";
        cout << student.marks << "\n";

        found = 1;
    }

    file.close();

    if (!found)
        cout << "\nNo student records found.";
}

void searchStudent()
{
    Student student;
    int rollNo;
    int found = 0;
    char line[200];

    cout << "\nEnter roll number to search: ";
    cin >> rollNo;

    ifstream file(FILE_NAME, ios::in);

    if (!file)
    {
        cout << "\nNo student records found.";
        return;
    }

    while (file.getline(line, 200))
    {
        sscanf(line, "%d,%[^,],%d,%[^,],%f", 
               &student.rollNo, student.name, &student.age, student.course, &student.marks);
        
        if (student.rollNo == rollNo)
        {
            cout << "\n\nStudent found.\n";
            cout << "----------------------\n";
            cout << "Roll Number : " << student.rollNo << "\n";
            cout << "Name        : " << student.name << "\n";
            cout << "Age         : " << student.age << "\n";
            cout << "Course      : " << student.course << "\n";
            cout << "Marks       : " << student.marks << "\n";

            found = 1;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nStudent record not found.";
}

void updateStudent()
{
    Student student;
    int rollNo;
    int found = 0;
    char line[200];

    cout << "\nEnter roll number to update: ";
    cin >> rollNo;

    ifstream file(FILE_NAME, ios::in);
    ofstream temp("temp.txt", ios::out);

    if (!file)
    {
        cout << "\nNo student records found.";
        return;
    }

    while (file.getline(line, 200))
    {
        sscanf(line, "%d,%[^,],%d,%[^,],%f", 
               &student.rollNo, student.name, &student.age, student.course, &student.marks);
        
        if (student.rollNo == rollNo)
        {
            cout << "\nEnter new student details:\n";

            cin.ignore();

            cout << "Enter new name: ";
            cin.getline(student.name, 50);

            cout << "Enter new age: ";
            cin >> student.age;

            cin.ignore();

            cout << "Enter new course: ";
            cin.getline(student.course, 50);

            cout << "Enter new marks: ";
            cin >> student.marks;

            found = 1;
        }

        temp << student.rollNo << ",";
        temp << student.name << ",";
        temp << student.age << ",";
        temp << student.course << ",";
        temp << student.marks << "\n";
    }

    file.close();
    temp.close();

    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (found)
        cout << "\nStudent record updated successfully.";
    else
        cout << "\nStudent record not found.";
}

void deleteStudent()
{
    Student student;
    int rollNo;
    int found = 0;
    char line[200];

    cout << "\nEnter roll number to delete: ";
    cin >> rollNo;

    ifstream file(FILE_NAME, ios::in);
    ofstream temp("temp.txt", ios::out);

    if (!file)
    {
        cout << "\nNo student records found.";
        return;
    }

    while (file.getline(line, 200))
    {
        sscanf(line, "%d,%[^,],%d,%[^,],%f", 
               &student.rollNo, student.name, &student.age, student.course, &student.marks);
        
        if (student.rollNo == rollNo)
            found = 1;
        else
        {
            temp << student.rollNo << ",";
            temp << student.name << ",";
            temp << student.age << ",";
            temp << student.course << ",";
            temp << student.marks << "\n";
        }
    }

    file.close();
    temp.close();

    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (found)
        cout << "\nStudent record deleted successfully.";
    else
        cout << "\nStudent record not found.";
}

void menu()
{
    cout << "\n\n====================================";
    cout << "\n       STUDENT MANAGEMENT SYSTEM";
    cout << "\n====================================";
    cout << "\n1. Add Student";
    cout << "\n2. Display All Students";
    cout << "\n3. Search Student";
    cout << "\n4. Update Student";
    cout << "\n5. Delete Student";
    cout << "\n6. Exit";
    cout << "\n====================================";
    cout << "\nEnter your choice: ";
}

void main()
{
    int choice;

    clrscr();

    do
    {
        menu();
        cin >> choice;

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\n\nThank you for using the system.";
                break;

            default:
                cout << "\n\nInvalid choice.";
        }

        if (choice != 6)
        {
            cout << "\n\nPress any key to continue...";
            getch();
            clrscr();
        }

    } while(choice != 6);

    getch();
}