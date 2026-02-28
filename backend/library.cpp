// Disable security warnings on Windows - MUST be before all includes
#ifdef _WIN32
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable: 4996)
#endif

#include "library.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <time.h>
using namespace std;

// Constructor - loads data from files
Library::Library() {
    loadBooksFromFile();
    loadMembersFromFile();
}

// Validation helper - check if string contains only digits
bool Library::isNumber(string str) {
    if (str.empty()) return false;
    for (int i = 0; i < (int)str.length(); i++) {
        if (str[i] < '0' || str[i] > '9') return false;
    }
    return true;
}

// Helper: get today's date as YYYY-MM-DD (zero-padded)
static string getCurrentDate() {
    time_t now;
    time(&now);
    struct tm ltm;
    char buffer[11];

#ifdef _WIN32
    localtime_s(&ltm, &now);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", &ltm);
#else
    struct tm* tmp = localtime(&now);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", tmp);
#endif

    return string(buffer);
}

// Helper: days between two YYYY-MM-DD dates using mktime (date2 - date1)
static int daysBetweenDates(const string& date1, const string& date2) {
    int y1, m1, d1, y2, m2, d2;
    char dash;

    stringstream ss1(date1); ss1 >> y1 >> dash >> m1 >> dash >> d1;
    stringstream ss2(date2); ss2 >> y2 >> dash >> m2 >> dash >> d2;

    struct tm tm1 = {0};
    tm1.tm_year = y1 - 1900; tm1.tm_mon = m1 - 1; tm1.tm_mday = d1; tm1.tm_hour = 12;

    struct tm tm2 = {0};
    tm2.tm_year = y2 - 1900; tm2.tm_mon = m2 - 1; tm2.tm_mday = d2; tm2.tm_hour = 12;

    time_t time1 = mktime(&tm1);
    time_t time2 = mktime(&tm2);

    double diffSeconds = difftime(time2, time1);
    return (int)(diffSeconds / (60 * 60 * 24));
}

// Add method to get all issued books
vector<pair<Member, IssuedBookInfo>> Library::getAllIssuedBooks() {
    vector<pair<Member, IssuedBookInfo>> result;
    for (int i = 0; i < (int)members.size(); i++) {
        vector<IssuedBookInfo> issued = members[i].getIssuedBooks();
        for (int j = 0; j < (int)issued.size(); j++) {
            if (!issued[j].isReturned) {
                result.push_back(make_pair(members[i], issued[j]));
            }
        }
    }
    return result;
}

// ========== FILE HANDLING METHODS ==========

void Library::loadBooksFromFile() {
    ifstream file("books.txt");
    if (!file.is_open()) {
        ofstream newFile("books.txt");
        Book b1(101, "The C++ Programming Language", "Bjarne Stroustrup", "Programming", 5);
        Book b2(102, "Clean Code", "Robert Martin", "Programming", 3);
        Book b3(103, "The Alchemist", "Paulo Coelho", "Fiction", 4);
        Book b4(104, "Introduction to Algorithms", "Thomas Cormen", "Computer Science", 2);
        books.push_back(b1); books.push_back(b2);
        books.push_back(b3); books.push_back(b4);
        saveBooksToFile();
        newFile.close();
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        int id, qty;
        string title, author, category;
        bool available;
        ss >> id; ss.ignore();
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, category, '|');
        ss >> qty >> available;
        Book book(id, title, author, category, qty);
        book.setAvailability(available);
        books.push_back(book);
    }
    file.close();
}

void Library::saveBooksToFile() {
    ofstream file("books.txt");
    for (int i = 0; i < (int)books.size(); i++) {
        file << books[i].getBookID()    << "|"
             << books[i].getTitle()     << "|"
             << books[i].getAuthor()    << "|"
             << books[i].getCategory()  << "|"
             << books[i].getQuantity()  << " "
             << books[i].getAvailability() << endl;
    }
    file.close();
}

void Library::loadMembersFromFile() {
    ifstream file("members.txt");
    if (!file.is_open()) {
        ofstream newFile("members.txt");
        members.push_back(Member(1001, "John Doe",    "Computer Science", "john@email.com"));
        members.push_back(Member(1002, "Jane Smith",  "Mathematics",      "jane@email.com"));
        members.push_back(Member(1003, "Bob Johnson", "Physics",          "bob@email.com"));
        saveMembersToFile();
        newFile.close();
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        int id;
        string name, dept, contact;
        ss >> id; ss.ignore();
        getline(ss, name, '|');
        getline(ss, dept, '|');
        getline(ss, contact, '|');
        Member member(id, name, dept, contact);
        members.push_back(member);
    }
    file.close();
}

void Library::saveMembersToFile() {
    ofstream file("members.txt");
    for (int i = 0; i < (int)members.size(); i++) {
        file << members[i].getMemberID()   << "|"
             << members[i].getName()       << "|"
             << members[i].getDepartment() << "|"
             << members[i].getContact()    << endl;
    }
    file.close();
}

// ========== BOOK MANAGEMENT ==========

void Library::addBook() {
    clearScreen();
    cout << "\n===== ADD NEW BOOK =====\n" << endl;
    int id, quantity;
    string title, author, category, input;

    cout << "Enter Book ID: ";
    cin >> input;
    while (!isNumber(input)) { cout << "Invalid input! Book ID must be a number: "; cin >> input; }
    id = stoi(input);

    if (findBookByID(id) != nullptr) {
        cout << "Book ID already exists! Press Enter to continue...";
        cin.ignore(); cin.get(); return;
    }

    cin.ignore();
    cout << "Enter Title: ";    getline(cin, title);
    cout << "Enter Author: ";   getline(cin, author);
    cout << "Enter Category: "; getline(cin, category);

    cout << "Enter Quantity: ";
    cin >> input;
    while (!isNumber(input)) { cout << "Invalid input! Quantity must be a number: "; cin >> input; }
    quantity = stoi(input);

    Book newBook(id, title, author, category, quantity);
    books.push_back(newBook);
    saveBooksToFile();

    cout << "\nBook added successfully!" << endl;
    cout << "Press Enter to continue...";
    cin.ignore(); cin.get();
}

void Library::viewAllBooks() {
    clearScreen();
    cout << "\n===== ALL BOOKS =====\n" << endl;

    if (books.empty()) {
        cout << "No books in library." << endl;
        cout << "\nAdding sample books...\n" << endl;
        books.push_back(Book(101, "The C++ Programming Language", "Bjarne Stroustrup", "Programming", 5));
        books.push_back(Book(102, "Clean Code", "Robert Martin", "Programming", 3));
        books.push_back(Book(103, "The Alchemist", "Paulo Coelho", "Fiction", 4));
        books.push_back(Book(104, "Introduction to Algorithms", "Thomas Cormen", "Computer Science", 2));
        saveBooksToFile();
    }

    for (int i = 0; i < (int)books.size(); i++) books[i].displayBookInfo();
    cout << "Total Books: " << books.size() << endl;

    cout << "\nPress Enter to continue...";
    cin.get();
    cin.ignore();
}

Book* Library::findBookByID(int id) {
    for (int i = 0; i < (int)books.size(); i++)
        if (books[i].getBookID() == id) return &books[i];
    return nullptr;
}

void Library::searchBook() {
    clearScreen();
    cout << "\n===== SEARCH BOOK =====\n" << endl;
    cout << "1. Search by ID" << endl;
    cout << "2. Search by Title" << endl;
    cout << "3. Search by Author" << endl;
    cout << "Enter choice: ";

    int choice;
    string input;
    cin >> input;
    while (!isNumber(input) || (stoi(input) < 1 || stoi(input) > 3)) {
        cout << "Invalid choice! Please enter 1, 2, or 3: "; cin >> input;
    }
    choice = stoi(input);

    string searchTerm;
    bool found = false;

    switch(choice) {
        case 1: {
            cout << "Enter Book ID: ";
            cin >> input;
            while (!isNumber(input)) { cout << "Invalid input! Book ID must be a number: "; cin >> input; }
            int id = stoi(input);
            cout << "\nSEARCH RESULTS:\n------------------------\n";
            for (int i = 0; i < (int)books.size(); i++)
                if (books[i].getBookID() == id) { books[i].displayBookInfo(); found = true; }
            break;
        }
        case 2: {
            cin.ignore();
            cout << "Enter Title: "; getline(cin, searchTerm);
            cout << "\nSEARCH RESULTS:\n------------------------\n";
            for (int i = 0; i < (int)books.size(); i++)
                if (books[i].getTitle().find(searchTerm) != string::npos) { books[i].displayBookInfo(); found = true; }
            break;
        }
        case 3: {
            cin.ignore();
            cout << "Enter Author: "; getline(cin, searchTerm);
            cout << "\nSEARCH RESULTS:\n------------------------\n";
            for (int i = 0; i < (int)books.size(); i++)
                if (books[i].getAuthor().find(searchTerm) != string::npos) { books[i].displayBookInfo(); found = true; }
            break;
        }
    }

    if (!found) cout << "No books found!" << endl;
    cout << "\nPress Enter to continue...";
    cin.get();
}

void Library::updateBook() {
    clearScreen();
    cout << "\n===== UPDATE BOOK =====\n" << endl;
    int id;
    string input;

    cout << "Enter Book ID to update: ";
    cin >> input;
    while (!isNumber(input)) { cout << "Invalid input! Book ID must be a number: "; cin >> input; }
    id = stoi(input);
    cin.ignore();

    Book* book = findBookByID(id);
    if (book == nullptr) {
        cout << "Book not found!" << endl;
        cout << "Press Enter to continue..."; cin.get(); return;
    }

    cout << "\nCurrent Book Details:\n";
    book->displayBookInfo();

    string newTitle, newAuthor, newCategory, qtyInput;
    int newQuantity;

    cout << "Enter new Title (press Enter to skip): ";    getline(cin, newTitle);
    if (!newTitle.empty()) book->setTitle(newTitle);

    cout << "Enter new Author (press Enter to skip): ";   getline(cin, newAuthor);
    if (!newAuthor.empty()) book->setAuthor(newAuthor);

    cout << "Enter new Category (press Enter to skip): "; getline(cin, newCategory);
    if (!newCategory.empty()) book->setCategory(newCategory);

    cout << "Enter new Quantity (or -1 to skip): ";
    cin >> qtyInput;
    while (!isNumber(qtyInput) && qtyInput != "-1") {
        cout << "Invalid input! Quantity must be a number: "; cin >> qtyInput;
    }
    newQuantity = stoi(qtyInput);
    if (newQuantity != -1) book->setQuantity(newQuantity);

    saveBooksToFile();
    cout << "\nBook updated successfully!" << endl;
    cout << "Press Enter to continue...";
    cin.ignore(); cin.get();
}

void Library::deleteBook() {
    clearScreen();
    cout << "\n===== DELETE BOOK =====\n" << endl;
    int id;
    string input;

    cout << "Enter Book ID to delete: ";
    cin >> input;
    while (!isNumber(input)) { cout << "Invalid input! Book ID must be a number: "; cin >> input; }
    id = stoi(input);
    cin.ignore();

    for (auto it = books.begin(); it != books.end(); ++it) {
        if (it->getBookID() == id) {
            cout << "\nBook to delete:\n";
            it->displayBookInfo();
            cout << "Are you sure? (y/n): ";
            char confirm; cin >> confirm; cin.ignore();
            if (confirm == 'y' || confirm == 'Y') {
                books.erase(it);
                saveBooksToFile();
                cout << "Book deleted successfully!" << endl;
            } else {
                cout << "Deletion cancelled." << endl;
            }
            cout << "Press Enter to continue..."; cin.get(); return;
        }
    }

    cout << "Book not found!" << endl;
    cout << "Press Enter to continue..."; cin.get();
}

// ========== MEMBER MANAGEMENT ==========

void Library::addMember() {
    clearScreen();
    cout << "\n===== ADD NEW MEMBER =====\n" << endl;
    int id;
    string name, dept, contact, input;

    cout << "Enter Member ID: ";
    cin >> input;
    while (!isNumber(input)) { cout << "Invalid input! Member ID must be a number: "; cin >> input; }
    id = stoi(input);

    if (findMemberByID(id) != nullptr) {
        cout << "Member ID already exists! Press Enter to continue...";
        cin.ignore(); cin.get(); return;
    }

    cin.ignore();
    cout << "Enter Name: ";             getline(cin, name);
    cout << "Enter Department/Class: "; getline(cin, dept);
    cout << "Enter Contact: ";          getline(cin, contact);

    Member newMember(id, name, dept, contact);
    members.push_back(newMember);
    saveMembersToFile();

    cout << "\nMember added successfully!" << endl;
    cout << "Press Enter to continue..."; cin.get();
}

void Library::viewAllMembers() {
    clearScreen();
    cout << "\n===== ALL MEMBERS =====\n" << endl;

    if (members.empty()) {
        cout << "No members registered." << endl;
        cout << "\nAdding sample members...\n" << endl;
        members.push_back(Member(1001, "John Doe",    "Computer Science", "john@email.com"));
        members.push_back(Member(1002, "Jane Smith",  "Mathematics",      "jane@email.com"));
        members.push_back(Member(1003, "Bob Johnson", "Physics",          "bob@email.com"));
        saveMembersToFile();
    }

    for (int i = 0; i < (int)members.size(); i++) {
        cout << "Member ID: "  << members[i].getMemberID()   << endl;
        cout << "Name: "       << members[i].getName()       << endl;
        cout << "Department: " << members[i].getDepartment() << endl;
        cout << "Contact: "    << members[i].getContact()    << endl;

        vector<IssuedBookInfo> issued = members[i].getIssuedBooks();
        bool anyActive = false;
        for (int j = 0; j < (int)issued.size(); j++)
            if (!issued[j].isReturned) { anyActive = true; break; }

        cout << "Books Issued: ";
        if (!anyActive) {
            cout << "None" << endl;
        } else {
            cout << endl;
            for (int j = 0; j < (int)issued.size(); j++) {
                if (!issued[j].isReturned) {
                    Book* book = findBookByID(issued[j].bookID);
                    if (book != nullptr)
                        cout << "  - " << book->getTitle() << " (ID: " << issued[j].bookID
                             << ") | Due: " << issued[j].dueDate << endl;
                    else
                        cout << "  - Book ID: " << issued[j].bookID << " | Due: " << issued[j].dueDate << endl;
                }
            }
        }
        cout << "------------------------" << endl;
    }
    cout << "Total Members: " << members.size() << endl;

    cout << "\nPress Enter to continue...";
    cin.get();
    cin.ignore();
}

void Library::searchMember() {
    clearScreen();
    cout << "\n===== SEARCH MEMBER =====\n" << endl;
    int id;
    string input;

    cout << "Enter Member ID: ";
    cin >> input;
    while (!isNumber(input)) { cout << "Invalid input! Member ID must be a number: "; cin >> input; }
    id = stoi(input);
    cin.ignore();

    Member* member = findMemberByID(id);
    if (member != nullptr) {
        cout << "\nMEMBER FOUND:\n------------------------\n";
        cout << "Member ID: "  << member->getMemberID()   << endl;
        cout << "Name: "       << member->getName()       << endl;
        cout << "Department: " << member->getDepartment() << endl;
        cout << "Contact: "    << member->getContact()    << endl;

        vector<IssuedBookInfo> issued = member->getIssuedBooks();
        bool anyActive = false;
        for (int j = 0; j < (int)issued.size(); j++)
            if (!issued[j].isReturned) { anyActive = true; break; }

        cout << "Books Issued: ";
        if (!anyActive) {
            cout << "None" << endl;
        } else {
            cout << endl;
            for (int j = 0; j < (int)issued.size(); j++) {
                if (!issued[j].isReturned) {
                    Book* book = findBookByID(issued[j].bookID);
                    if (book != nullptr)
                        cout << "  - " << book->getTitle() << " (ID: " << issued[j].bookID
                             << ") | Due: " << issued[j].dueDate << endl;
                    else
                        cout << "  - Book ID: " << issued[j].bookID << " | Due: " << issued[j].dueDate << endl;
                }
            }
        }
        cout << "------------------------\n";
    } else {
        cout << "Member not found!" << endl;
    }

    cout << "\nPress Enter to continue..."; cin.get();
}

void Library::updateMember() {
    clearScreen();
    cout << "\n===== UPDATE MEMBER =====\n" << endl;
    int id;
    string input;

    cout << "Enter Member ID to update: ";
    cin >> input;
    while (!isNumber(input)) { cout << "Invalid input! Member ID must be a number: "; cin >> input; }
    id = stoi(input);
    cin.ignore();

    Member* member = findMemberByID(id);
    if (member == nullptr) {
        cout << "Member not found!" << endl;
        cout << "Press Enter to continue..."; cin.get(); return;
    }

    cout << "\nCurrent Member Details:\n";
    cout << "Member ID: "  << member->getMemberID()   << endl;
    cout << "Name: "       << member->getName()       << endl;
    cout << "Department: " << member->getDepartment() << endl;
    cout << "Contact: "    << member->getContact()    << endl;

    string newName, newDept, newContact;
    cout << "Enter new Name (press Enter to skip): ";             getline(cin, newName);
    if (!newName.empty()) member->setName(newName);
    cout << "Enter new Department/Class (press Enter to skip): "; getline(cin, newDept);
    if (!newDept.empty()) member->setDepartment(newDept);
    cout << "Enter new Contact (press Enter to skip): ";          getline(cin, newContact);
    if (!newContact.empty()) member->setContact(newContact);

    saveMembersToFile();
    cout << "\nMember updated successfully!" << endl;
    cout << "Press Enter to continue..."; cin.get();
}

void Library::deleteMember() {
    clearScreen();
    cout << "\n===== DELETE MEMBER =====\n" << endl;
    int id;
    string input;

    cout << "Enter Member ID to delete: ";
    cin >> input;
    while (!isNumber(input)) { cout << "Invalid input! Member ID must be a number: "; cin >> input; }
    id = stoi(input);
    cin.ignore();

    for (auto it = members.begin(); it != members.end(); ++it) {
        if (it->getMemberID() == id) {
            cout << "\nMember to delete:\n";
            cout << "Member ID: "  << it->getMemberID()   << endl;
            cout << "Name: "       << it->getName()       << endl;
            cout << "Department: " << it->getDepartment() << endl;
            cout << "Contact: "    << it->getContact()    << endl;

            cout << "Are you sure? (y/n): ";
            char confirm; cin >> confirm; cin.ignore();
            if (confirm == 'y' || confirm == 'Y') {
                members.erase(it);
                saveMembersToFile();
                cout << "Member deleted successfully!" << endl;
            } else {
                cout << "Deletion cancelled." << endl;
            }
            cout << "Press Enter to continue..."; cin.get(); return;
        }
    }

    cout << "Member not found!" << endl;
    cout << "Press Enter to continue..."; cin.get();
}

Member* Library::findMemberByID(int id) {
    for (int i = 0; i < (int)members.size(); i++)
        if (members[i].getMemberID() == id) return &members[i];
    return nullptr;
}

void Library::issueBook() {
    clearScreen();
    cout << "\n===== ISSUE BOOK =====\n" << endl;

    int memberId, bookId;
    string input;

    cout << "Enter Member ID: ";
    cin >> input;
    while (!isNumber(input)) { cout << "Invalid input! Member ID must be a number: "; cin >> input; }
    memberId = stoi(input);

    Member* member = findMemberByID(memberId);
    if (member == nullptr) {
        cout << "Member not found!" << endl;
        cout << "Press Enter to continue..."; cin.ignore(); cin.get(); return;
    }

    cout << "Enter Book ID: ";
    cin >> input;
    while (!isNumber(input)) { cout << "Invalid input! Book ID must be a number: "; cin >> input; }
    bookId = stoi(input);

    Book* book = findBookByID(bookId);
    if (book == nullptr) {
        cout << "Book not found!" << endl;
        cout << "Press Enter to continue..."; cin.ignore(); cin.get(); return;
    }

    if (book->getQuantity() <= 0) {
        cout << "Cannot issue: Book quantity is 0!" << endl;
        cout << "Press Enter to continue..."; cin.ignore(); cin.get(); return;
    }

    if (member->hasIssuedBook(bookId)) {
        cout << "Member has already issued this book!" << endl;
        cout << "Press Enter to continue..."; cin.ignore(); cin.get(); return;
    }

    string issueDate, dueDate;
    cin.ignore();

    cout << "\nEnter Issue Date (YYYY-MM-DD) [press Enter for today]: ";
    getline(cin, issueDate);
    if (issueDate.empty()) issueDate = getCurrentDate();

    // Get due date with validation
    bool validDueDate = false;
    while (!validDueDate) {
        cout << "Enter Due Date (YYYY-MM-DD) [min 1 day from issue]: ";
        getline(cin, dueDate);

        if (dueDate.empty()) {
            // Default 14 days — use mktime for accuracy
            int y, m, d; char dash;
            stringstream ss(issueDate); ss >> y >> dash >> m >> dash >> d;

            struct tm t = {0};
            t.tm_year = y - 1900; t.tm_mon = m - 1; t.tm_mday = d + 14; t.tm_hour = 12;
            mktime(&t); // normalise (handles month/year rollover)

            char buf[11];
            strftime(buf, sizeof(buf), "%Y-%m-%d", &t);
            dueDate = string(buf);
            validDueDate = true;
        } else {
            int daysDiff = daysBetweenDates(issueDate, dueDate);
            if (daysDiff < 1) {
                cout << "Error: Due date must be at least 1 day after issue date!" << endl;
            } else {
                validDueDate = true;
            }
        }
    }

    book->setQuantity(book->getQuantity() - 1);
    book->setAvailability(book->getQuantity() > 0);
    member->issueBook(bookId, issueDate, dueDate);
    saveBooksToFile();

    cout << "\nBook issued successfully!" << endl;
    cout << "Issue Date : " << issueDate << endl;
    cout << "Due Date   : " << dueDate   << " (" << daysBetweenDates(issueDate, dueDate) << " days)" << endl;
    cout << "Press Enter to continue..."; cin.get();
}

void Library::returnBook() {
    clearScreen();
    cout << "\n===== RETURN BOOK =====\n" << endl;

    int memberId, bookId;
    string input;

    cout << "Enter Member ID: ";
    cin >> input;
    while (!isNumber(input)) { cout << "Invalid input! Member ID must be a number: "; cin >> input; }
    memberId = stoi(input);

    Member* member = findMemberByID(memberId);
    if (member == nullptr) {
        cout << "Member not found!" << endl;
        cout << "Press Enter to continue..."; cin.ignore(); cin.get(); return;
    }

    cout << "Enter Book ID: ";
    cin >> input;
    while (!isNumber(input)) { cout << "Invalid input! Book ID must be a number: "; cin >> input; }
    bookId = stoi(input);

    Book* book = findBookByID(bookId);
    if (book == nullptr) {
        cout << "Book not found!" << endl;
        cout << "Press Enter to continue..."; cin.ignore(); cin.get(); return;
    }

    if (!member->hasIssuedBook(bookId)) {
        cout << "This book was not issued to this member!" << endl;
        cout << "Press Enter to continue..."; cin.ignore(); cin.get(); return;
    }

    IssuedBookInfo* info = member->getIssuedBookInfo(bookId);
    if (info != nullptr) {
        cout << "\nIssue Date : " << info->issueDate << " | Due Date: " << info->dueDate << endl;
    }

    string returnDate;
    cin.ignore();
    cout << "Enter Return Date (YYYY-MM-DD) [press Enter for today]: ";
    getline(cin, returnDate);
    if (returnDate.empty()) returnDate = getCurrentDate();

    double fine = member->calculateFine(bookId, returnDate);
    if (fine > 0) {
        int daysLate = daysBetweenDates(info->dueDate, returnDate);
        cout << "\n*** LATE RETURN ***" << endl;
        cout << "Days overdue         : " << daysLate << " days" << endl;
        cout << "Fine (Rs. 200/day)   : Rs. " << fine << endl;
        cout << "\nProcess fine payment? (y/n): ";
        char pay; cin >> pay; cin.ignore();
        if (pay == 'y' || pay == 'Y') {
            cout << "Payment of Rs. " << fine << " received. Thank you!" << endl;
        } else {
            cout << "Fine must be paid before returning the book!" << endl;
            cout << "Press Enter to continue..."; cin.get(); return;
        }
    } else {
        cout << "\nNo fine. Book returned on time!" << endl;
    }

    book->setQuantity(book->getQuantity() + 1);
    book->setAvailability(true);
    member->returnBook(bookId);
    saveBooksToFile();

    cout << "\nBook returned successfully!" << endl;
    cout << "Press Enter to continue..."; cin.get();
}

void Library::viewIssuedBooks() {
    clearScreen();
    cout << "\n===== ISSUED BOOKS RECORDS =====\n" << endl;

    bool hasIssued = false;
    string today = getCurrentDate();

    for (int i = 0; i < (int)members.size(); i++) {
        vector<IssuedBookInfo> issued = members[i].getIssuedBooks();
        bool memberHasActive = false;
        for (int j = 0; j < (int)issued.size(); j++)
            if (!issued[j].isReturned) { memberHasActive = true; break; }

        if (memberHasActive) {
            hasIssued = true;
            cout << "Member: " << members[i].getName()
                 << " (ID: "  << members[i].getMemberID() << ")" << endl;
            cout << "Issued Books:" << endl;

            for (int j = 0; j < (int)issued.size(); j++) {
                if (!issued[j].isReturned) {
                    Book* book = findBookByID(issued[j].bookID);
                    string title = (book != nullptr) ? book->getTitle() : "Unknown";
                    cout << "  - " << title << " (ID: " << issued[j].bookID << ")" << endl;
                    cout << "    Issue: " << issued[j].issueDate
                         << " | Due: "   << issued[j].dueDate << endl;

                    int daysLate = daysBetweenDates(issued[j].dueDate, today);
                    if (daysLate > 0) {
                        cout << "    *** OVERDUE by " << daysLate
                             << " day(s) | Fine: Rs. " << daysLate * 200 << " ***" << endl;
                    }
                }
            }
            cout << endl;
        }
    }

    if (!hasIssued) cout << "No books are currently issued." << endl;

    cout << "\nPress Enter to continue...";
    cin.get();
    cin.ignore();
}

// ========== UTILITY METHODS ==========

void Library::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void Library::showMainMenu() {
    int choice;
    string input;

    do {
        clearScreen();
        cout << "\n=====================================" << endl;
        cout << "     HAVEN KNOWLEDGE LIBRARY"          << endl;
        cout << "=====================================" << endl;
        cout << "1.  Add Book"          << endl;
        cout << "2.  View All Books"    << endl;
        cout << "3.  Search Book"       << endl;
        cout << "4.  Update Book"       << endl;
        cout << "5.  Delete Book"       << endl;
        cout << "6.  Add Member"        << endl;
        cout << "7.  View All Members"  << endl;
        cout << "8.  Search Member"     << endl;
        cout << "9.  Update Member"     << endl;
        cout << "10. Delete Member"     << endl;
        cout << "11. Issue Book"        << endl;
        cout << "12. Return Book"       << endl;
        cout << "13. View Issued Books" << endl;
        cout << "14. Exit"              << endl;
        cout << "=====================================" << endl;
        cout << "Enter your choice: ";
        cin >> input;

        while (!isNumber(input) || (stoi(input) < 1 || stoi(input) > 14)) {
            cout << "Invalid choice! Please enter a number between 1 and 14: ";
            cin >> input;
        }
        choice = stoi(input);

        switch(choice) {
            case 1:  addBook();         break;
            case 2:  viewAllBooks();    break;
            case 3:  searchBook();      break;
            case 4:  updateBook();      break;
            case 5:  deleteBook();      break;
            case 6:  addMember();       break;
            case 7:  viewAllMembers();  break;
            case 8:  searchMember();    break;
            case 9:  updateMember();    break;
            case 10: deleteMember();    break;
            case 11: issueBook();       break;
            case 12: returnBook();      break;
            case 13: viewIssuedBooks(); break;
            case 14:
                cout << "\nThank you for using Haven Knowledge Library!" << endl;
                cout << "Goodbye!" << endl;
                break;
        }
    } while (choice != 14);
}