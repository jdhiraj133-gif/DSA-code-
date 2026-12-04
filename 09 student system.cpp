#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10;

// Student Structure
struct Student
{
    int rollNo;
    string name;
    string department;
    string courses[10];
    int courseCount;

    Student* next;
};

// Hash Table using Chaining
Student* hashTable[SIZE] = {NULL};

// Linked List Head
Student* head = NULL;

// Hash Function
int hashFunction(int rollNo)
{
    return rollNo % SIZE;
}

// Search Student using Hash Table
Student* searchStudent(int rollNo)
{
    int index = hashFunction(rollNo);

    Student* temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->rollNo == rollNo)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

// Register New Student
void registerStudent()
{
    Student* newStudent = new Student;

    cout << "Enter Roll Number: ";
    cin >> newStudent->rollNo;

    if (searchStudent(newStudent->rollNo) != NULL)
    {
        cout << "Roll Number already exists!\n";
        delete newStudent;
        return;
    }

    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, newStudent->name);

    cout << "Enter Department: ";
    getline(cin, newStudent->department);

    newStudent->courseCount = 0;
    newStudent->next = NULL;

    // Insert into Linked List
    if (head == NULL)
        head = newStudent;
    else
    {
        Student* temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newStudent;
    }

    // Insert into Hash Table using Chaining
    int index = hashFunction(newStudent->rollNo);

    newStudent->next = hashTable[index];
    hashTable[index] = newStudent;

    cout << "Student Registered Successfully!\n";
}

// Display Students
void displayStudents()
{
    if (head == NULL)
    {
        cout << "No Students Found!\n";
        return;
    }

    Student* temp = head;

    cout << "\n--- Student Records ---\n";

    while (temp != NULL)
    {
        cout << "\nRoll Number: " << temp->rollNo;
        cout << "\nName: " << temp->name;
        cout << "\nDepartment: " << temp->department;

        cout << "\nCourses: ";

        for (int i = 0; i < temp->courseCount; i++)
            cout << temp->courses[i] << " ";

        cout << "\n";

        // Find next student in linked list
        temp = temp->next;
    }
}

// Search Student
void searchStudentDetails()
{
    int rollNo;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    Student* temp = searchStudent(rollNo);

    if (temp == NULL)
    {
        cout << "Student Not Found!\n";
        return;
    }

    cout << "\nStudent Found!\n";
    cout << "Roll Number: " << temp->rollNo << endl;
    cout << "Name: " << temp->name << endl;
    cout << "Department: " << temp->department << endl;
}

// Update Student
void updateStudent()
{
    int rollNo;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    Student* temp = searchStudent(rollNo);

    if (temp == NULL)
    {
        cout << "Student Not Found!\n";
        return;
    }

    cin.ignore();

    cout << "Enter New Name: ";
    getline(cin, temp->name);

    cout << "Enter New Department: ";
    getline(cin, temp->department);

    cout << "Student Updated Successfully!\n";
}

// Enroll Course
void enrollCourse()
{
    int rollNo;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    Student* temp = searchStudent(rollNo);

    if (temp == NULL)
    {
        cout << "Student Not Found!\n";
        return;
    }

    if (temp->courseCount >= 10)
    {
        cout << "Maximum Courses Reached!\n";
        return;
    }

    cin.ignore();

    string course;

    cout << "Enter Course Name: ";
    getline(cin, course);

    for (int i = 0; i < temp->courseCount; i++)
    {
        if (temp->courses[i] == course)
        {
            cout << "Already Enrolled!\n";
            return;
        }
    }

    temp->courses[temp->courseCount] = course;
    temp->courseCount++;

    cout << "Course Enrolled Successfully!\n";
}

// Withdraw Course
void withdrawCourse()
{
    int rollNo;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    Student* temp = searchStudent(rollNo);

    if (temp == NULL)
    {
        cout << "Student Not Found!\n";
        return;
    }

    cin.ignore();

    string course;

    cout << "Enter Course Name to Withdraw: ";
    getline(cin, course);

    for (int i = 0; i < temp->courseCount; i++)
    {
        if (temp->courses[i] == course)
        {
            for (int j = i; j < temp->courseCount - 1; j++)
                temp->courses[j] = temp->courses[j + 1];

            temp->courseCount--;

            cout << "Course Withdrawn Successfully!\n";
            return;
        }
    }

    cout << "Course Not Found!\n";
}

// Remove Student
void removeStudent()
{
    int rollNo;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    Student* target = searchStudent(rollNo);

    if (target == NULL)
    {
        cout << "Student Not Found!\n";
        return;
    }

    // Remove from Linked List
    if (head == target)
        head = head->next;
    else
    {
        Student* temp = head;

        while (temp->next != target)
            temp = temp->next;

        temp->next = target->next;
    }

    // Remove from Hash Table
    int index = hashFunction(rollNo);

    if (hashTable[index] == target)
        hashTable[index] = target->next;
    else
    {
        Student* temp = hashTable[index];

        while (temp->next != target)
            temp = temp->next;

        temp->next = target->next;
    }

    delete target;

    cout << "Student Removed Successfully!\n";
}

// Main Function
int main()
{
    int choice;

    do
    {
        cout << "\n===== UNIVERSITY STUDENT SYSTEM =====\n";
        cout << "1. Register Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Enroll Course\n";
        cout << "6. Withdraw Course\n";
        cout << "7. Remove Student\n";
        cout << "8. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                registerStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudentDetails();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                enrollCourse();
                break;

            case 6:
                withdrawCourse();
                break;

            case 7:
                removeStudent();
                break;

            case 8:
                cout << "Thank You!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}
