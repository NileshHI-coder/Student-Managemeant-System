#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>

using namespace std;

class Student
{
private:
    int rollNo;
    string name;
    int age;
    string course;

public:

    // Add Student
    void addStudent()
    {
        cout << "\nEnter Roll Number: ";
        cin >> rollNo;

        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;

        cin.ignore();

        cout << "Enter Course: ";
        getline(cin, course);
    }

    // Display Student
    void showStudent()
    {
        cout << "\n---------------------------";
        cout << "\nRoll Number : " << rollNo;
        cout << "\nName        : " << name;
        cout << "\nAge         : " << age;
        cout << "\nCourse      : " << course;
        cout << "\n---------------------------\n";
    }

    // Return Roll Number
    int getRollNo()
    {
        return rollNo;
    }

    // Update Student
    void updateStudent()
    {
        cin.ignore();

        cout << "\nEnter New Name: ";
        getline(cin, name);

        cout << "Enter New Age: ";
        cin >> age;

        cin.ignore();

        cout << "Enter New Course: ";
        getline(cin, course);
    }

    // Write Data to File
    void writeToFile(ofstream &file)
    {
        file << rollNo << endl;
        file << name << endl;
        file << age << endl;
        file << course << endl;
    }

    // Read Data from File
    bool readFromFile(ifstream &file)
    {
        if (!(file >> rollNo))
        {
            return false;
        }

        file.ignore();

        getline(file, name);

        file >> age;

        file.ignore();

        getline(file, course);

        return true;
    }
};

// Add Record
void addRecord()
{
    Student s;

    ofstream file("students.txt", ios::app);

    s.addStudent();

    s.writeToFile(file);

    file.close();

    cout << "\nStudent Record Added Successfully!\n";
}

// Display All Records
void displayRecords()
{
    Student s;

    ifstream file("students.txt");

    if (!file)
    {
        cout << "\nNo Records Found!\n";
        return;
    }

    while (s.readFromFile(file))
    {
        s.showStudent();
    }

    file.close();
}

// Search Record
void searchRecord()
{
    Student s;

    int roll;

    bool found = false;

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    ifstream file("students.txt");

    while (s.readFromFile(file))
    {
        if (s.getRollNo() == roll)
        {
            s.showStudent();
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
    {
        cout << "\nRecord Not Found!\n";
    }
}

// Update Record
void updateRecord()
{
    Student s;

    int roll;

    bool found = false;

    cout << "\nEnter Roll Number to Update: ";
    cin >> roll;

    ifstream file("students.txt");

    ofstream temp("temp.txt");

    while (s.readFromFile(file))
    {
        if (s.getRollNo() == roll)
        {
            cout << "\nEnter New Details:\n";

            s.updateStudent();

            found = true;
        }

        s.writeToFile(temp);
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
    {
        cout << "\nRecord Updated Successfully!\n";
    }
    else
    {
        cout << "\nRecord Not Found!\n";
    }
}

// Delete Record
void deleteRecord()
{
    Student s;

    int roll;

    bool found = false;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("students.txt");

    ofstream temp("temp.txt");

    while (s.readFromFile(file))
    {
        if (s.getRollNo() != roll)
        {
            s.writeToFile(temp);
        }
        else
        {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
    {
        cout << "\nRecord Deleted Successfully!\n";
    }
    else
    {
        cout << "\nRecord Not Found!\n";
    }
}

// Main Function
int main()
{
    int choice;

    do
    {
        cout << "\n=================================";
        cout << "\n STUDENT MANAGEMENT SYSTEM";
        cout << "\n=================================";
        cout << "\n1. Add Student";
        cout << "\n2. Display All Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";
        cout << "\n=================================";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addRecord();
                break;

            case 2:
                displayRecords();
                break;

            case 3:
                searchRecord();
                break;

            case 4:
                updateRecord();
                break;

            case 5:
                deleteRecord();
                break;

            case 6:
                cout << "\nExiting Program...\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    system("pause");

    return 0;
}
