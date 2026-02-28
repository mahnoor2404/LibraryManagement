#ifndef LIBRARY_H
#define LIBRARY_H
#include <vector>
#include <string>
#include "book.h"
#include "member.h"
using namespace std;

class Library {
private:
    vector<Book> books;
    vector<Member> members;
    
    // File handling methods
    void loadBooksFromFile();
    void saveBooksToFile();
    void loadMembersFromFile();
    void saveMembersToFile();

public:
    // Constructor
    Library();
    
    // Book management
    void addBook();
    void viewAllBooks();
    void searchBook();
    void updateBook();
    void deleteBook();
    Book* findBookByID(int id);
    
    // Member management
    void addMember();
    void viewAllMembers();
    void searchMember();
    void updateMember();
    void deleteMember();
    Member* findMemberByID(int id);
    
    // Issue/Return System
    void issueBook();
    void returnBook();
    void viewIssuedBooks();
    
    // Menu and utilities
    void showMainMenu();
    void clearScreen();
    bool isNumber(string str);
    
    // NEW: API methods for integration
    vector<Book> getAllBooks() { return books; }
    vector<Member> getAllMembers() { return members; }
    vector<pair<Member, IssuedBookInfo>> getAllIssuedBooks();
};
#endif