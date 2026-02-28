#ifndef MEMBER_H
#define MEMBER_H
#include <string>
#include <vector>
using namespace std;

// Struct to store issued book info with dates
struct IssuedBookInfo {
    int bookID;
    string issueDate;
    string dueDate;
    bool isReturned;

    IssuedBookInfo(int id, string issue, string due) {
        bookID = id;
        issueDate = issue;
        dueDate = due;
        isReturned = false;
    }
};

class Member {
private:
    int memberID;
    string name;
    string department;
    string contact;
    vector<IssuedBookInfo> issuedBooks;

public:
    // Constructors
    Member();
    Member(int id, string n, string dept, string cont);

    // Getters
    int getMemberID();
    string getName();
    string getDepartment();
    string getContact();
    vector<IssuedBookInfo> getIssuedBooks();

    // Setters
    void setName(string n);
    void setDepartment(string dept);
    void setContact(string cont);

    // Book methods
    void issueBook(int bookID, string issueDate, string dueDate);
    void returnBook(int bookID);
    void displayMemberInfo();
    int getIssuedBooksCount();
    bool hasIssuedBook(int bookID);
    IssuedBookInfo* getIssuedBookInfo(int bookID);
    double calculateFine(int bookID, string returnDate);
};

#endif