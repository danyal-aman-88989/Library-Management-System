/*
    Module: Student System
    Owner: Farwa Eman
    Description: Header file containing declarations for the student system
*/


#include <string>
using namespace std;

// Struct for Book//
struct BookNode {
    int bookId;
    string title;
    BookNode* next;
    BookNode(int id, string t);
};

// Struct for Student//
struct Student {
    int studentId;
    string name;
    string department;
    BookNode* borrowedBooks;
    Student* next;
    Student(int id, string n, string d);
};

// Function declarations//
void addStudent();
Student* searchStudent(int id);
void displayStudents();
void issueBook();
void returnBook();
void searchStudentById();
int countBorrowedBooks(BookNode* head);
