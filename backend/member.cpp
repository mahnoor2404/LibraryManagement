// Disable security warnings on Windows - MUST be before all includes
#ifdef _WIN32
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable: 4996)
#endif

#include "member.h"
#include <iostream>
#include <sstream>
#include <ctime>
using namespace std;

// Default constructor
Member::Member() {
    memberID = 0;
    name = "";
    department = "";
    contact = "";
}

// Parameterized constructor
Member::Member(int id, string n, string dept, string cont) {
    memberID = id;
    name = n;
    department = dept;
    contact = cont;
}

// Getter implementations
int Member::getMemberID() { return memberID; }
string Member::getName() { return name; }
string Member::getDepartment() { return department; }
string Member::getContact() { return contact; }
vector<IssuedBookInfo> Member::getIssuedBooks() { return issuedBooks; }

// Setter implementations
void Member::setName(string n) { name = n; }
void Member::setDepartment(string dept) { department = dept; }
void Member::setContact(string cont) { contact = cont; }

// Helper: days between two YYYY-MM-DD dates (date2 - date1)
static int daysBetweenDates(string date1, string date2) {
    int y1, m1, d1, y2, m2, d2;
    char dash;
    stringstream ss1(date1);
    ss1 >> y1 >> dash >> m1 >> dash >> d1;
    stringstream ss2(date2);
    ss2 >> y2 >> dash >> m2 >> dash >> d2;
    int days1 = y1 * 365 + m1 * 30 + d1;
    int days2 = y2 * 365 + m2 * 30 + d2;
    return days2 - days1;
}

// Issue a book to member
void Member::issueBook(int bookID, string issueDate, string dueDate) {
    IssuedBookInfo info(bookID, issueDate, dueDate);
    issuedBooks.push_back(info);
    cout << "Book ID " << bookID << " issued to " << name << endl;
    cout << "Issue Date: " << issueDate << " | Due Date: " << dueDate << endl;
}

// Return a book from member
void Member::returnBook(int bookID) {
    for (int i = 0; i < (int)issuedBooks.size(); i++) {
        if (issuedBooks[i].bookID == bookID && !issuedBooks[i].isReturned) {
            issuedBooks[i].isReturned = true;
            cout << "Book ID " << bookID << " returned by " << name << endl;
            return;
        }
    }
    cout << "Book ID " << bookID << " not found in member's issued list!" << endl;
}

// Display member information
void Member::displayMemberInfo() {
    cout << "Member ID: " << memberID << endl;
    cout << "Name: " << name << endl;
    cout << "Department: " << department << endl;
    cout << "Contact: " << contact << endl;
    cout << "Books Issued: ";
    bool anyActive = false;
    for (int i = 0; i < (int)issuedBooks.size(); i++) {
        if (!issuedBooks[i].isReturned) { anyActive = true; break; }
    }
    if (!anyActive) {
        cout << "None";
    } else {
        cout << endl;
        for (int i = 0; i < (int)issuedBooks.size(); i++) {
            if (!issuedBooks[i].isReturned) {
                cout << "  - Book ID: " << issuedBooks[i].bookID
                     << " | Issue: " << issuedBooks[i].issueDate
                     << " | Due: "   << issuedBooks[i].dueDate << endl;
            }
        }
    }
    cout << endl;
    cout << "------------------------" << endl;
}

// Get count of currently issued (not returned) books
int Member::getIssuedBooksCount() {
    int count = 0;
    for (int i = 0; i < (int)issuedBooks.size(); i++) {
        if (!issuedBooks[i].isReturned) count++;
    }
    return count;
}

// Check if member currently has a specific book
bool Member::hasIssuedBook(int bookID) {
    for (int i = 0; i < (int)issuedBooks.size(); i++) {
        if (issuedBooks[i].bookID == bookID && !issuedBooks[i].isReturned)
            return true;
    }
    return false;
}

// Get pointer to active issued book info
IssuedBookInfo* Member::getIssuedBookInfo(int bookID) {
    for (int i = 0; i < (int)issuedBooks.size(); i++) {
        if (issuedBooks[i].bookID == bookID && !issuedBooks[i].isReturned)
            return &issuedBooks[i];
    }
    return nullptr;
}

// Calculate fine: 200 RS per day overdue
double Member::calculateFine(int bookID, string returnDate) {
    IssuedBookInfo* info = getIssuedBookInfo(bookID);
    if (info == nullptr) return 0.0;
    int daysLate = daysBetweenDates(info->dueDate, returnDate);
    if (daysLate > 0) return daysLate * 200.0;
    return 0.0;
}