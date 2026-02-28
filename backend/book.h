#ifndef BOOK_H
#define BOOK_H
#include <string>
using namespace std;

class Book {
private:
    int bookID;
    string title;
    string author;
    string category;
    int quantity;
    bool isAvailable;

public:
    // Constructor
    Book();
    Book(int id, string t, string a, string cat, int qty);
    
    // Getter methods
    int getBookID();
    string getTitle();
    string getAuthor();
    string getCategory();
    int getQuantity();
    bool getAvailability();
    
    // Setter methods
    void setTitle(string t);
    void setAuthor(string a);
    void setCategory(string cat);
    void setQuantity(int qty);
    void setAvailability(bool status);
    
    // Other methods
    void displayBookInfo();
};
#endif