#include "book.h"
#include <iostream>
using namespace std;

// Default constructor
Book::Book() {
    bookID = 0;
    title = "";
    author = "";
    category = "";
    quantity = 0;
    isAvailable = false;
}

// Parameterized constructor
Book::Book(int id, string t, string a, string cat, int qty) {
    bookID = id;
    title = t;
    author = a;
    category = cat;
    quantity = qty;
    isAvailable = (qty > 0);
}

// Getter implementations
int Book::getBookID() { return bookID; }
string Book::getTitle() { return title; }
string Book::getAuthor() { return author; }
string Book::getCategory() { return category; }
int Book::getQuantity() { return quantity; }
bool Book::getAvailability() { return isAvailable; }

// Setter implementations
void Book::setTitle(string t) { title = t; }
void Book::setAuthor(string a) { author = a; }
void Book::setCategory(string cat) { category = cat; }
void Book::setQuantity(int qty) { 
    quantity = qty;
    isAvailable = (qty > 0);
}
void Book::setAvailability(bool status) { isAvailable = status; }

// Display book info
void Book::displayBookInfo() {
    cout << "Book ID: " << bookID << endl;
    cout << "Title: " << title << endl;
    cout << "Author: " << author << endl;
    cout << "Category: " << category << endl;
    cout << "Quantity: " << quantity << endl;
    cout << "Status: " << (isAvailable ? "Available" : "Not Available") << endl;
    cout << "------------------------" << endl;
}