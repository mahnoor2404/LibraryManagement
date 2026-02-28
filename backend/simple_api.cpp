// Disable security warnings on Windows
#ifdef _WIN32
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable: 4996)
#endif

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <ctime>
#include <time.h>
#include <iomanip>

using namespace std;

// ========== DATE FUNCTIONS ==========
string getCurrentDate() {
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

// ========== JSON HELPER ==========
string getJsonValue(const string& json, const string& key) {
    string searchKey = "\"" + key + "\":";
    size_t pos = json.find(searchKey);
    if (pos == string::npos) return "";
    
    pos += searchKey.length();
    while (pos < json.length() && (json[pos] == ' ' || json[pos] == '\t')) pos++;
    
    if (json[pos] == '"') {
        pos++;
        size_t endPos = json.find("\"", pos);
        return json.substr(pos, endPos - pos);
    } else {
        size_t endPos = json.find_first_of(",}", pos);
        string value = json.substr(pos, endPos - pos);
        size_t start = value.find_first_not_of(" \t");
        size_t end = value.find_last_not_of(" \t");
        if (start != string::npos && end != string::npos) {
            value = value.substr(start, end - start + 1);
        }
        return value;
    }
}

// ========== FILE OPERATIONS ==========
bool addBookToFile(int id, string title, string author, string category, int quantity) {
    // Check if book exists
    ifstream inFile("books.txt");
    string line;
    
    if (inFile.is_open()) {
        while (getline(inFile, line)) {
            if (!line.empty()) {
                stringstream ss(line);
                int existingId;
                ss >> existingId;
                if (existingId == id) {
                    inFile.close();
                    return false;
                }
            }
        }
        inFile.close();
    }
    
    // Add new book
    ofstream outFile("books.txt", ios::app);
    if (!outFile.is_open()) return false;
    
    outFile << id << "|" << title << "|" << author << "|" << category << "|" << quantity << " " << (quantity > 0 ? 1 : 0) << endl;
    outFile.close();
    return true;
}

bool addMemberToFile(int id, string name, string dept, string contact) {
    // Check if member exists
    ifstream inFile("members.txt");
    string line;
    
    if (inFile.is_open()) {
        while (getline(inFile, line)) {
            if (!line.empty()) {
                stringstream ss(line);
                int existingId;
                ss >> existingId;
                if (existingId == id) {
                    inFile.close();
                    return false;
                }
            }
        }
        inFile.close();
    }
    
    // Add new member
    ofstream outFile("members.txt", ios::app);
    if (!outFile.is_open()) return false;
    
    outFile << id << "|" << name << "|" << dept << "|" << contact << endl;
    outFile.close();
    return true;
}

bool issueBookToFile(int memberId, string memberName, int bookId, string bookTitle) {
    // First check if book exists and has quantity > 0
    ifstream bookIn("books.txt");
    vector<string> bookLines;
    string line;
    bool bookFound = false;
    bool bookAvailable = false;
    int currentQuantity = 0;
    
    if (bookIn.is_open()) {
        while (getline(bookIn, line)) {
            if (!line.empty()) {
                stringstream ss(line);
                int id, qty, avail;
                string t, a, c;
                char delimiter;
                
                ss >> id >> delimiter;
                getline(ss, t, '|');
                getline(ss, a, '|');
                getline(ss, c, '|');
                ss >> qty >> avail;
                
                if (id == bookId) {
                    bookFound = true;
                    currentQuantity = qty;
                    if (qty > 0) {
                        bookAvailable = true;
                        qty--;
                        stringstream newLine;
                        newLine << id << "|" << t << "|" << a << "|" << c << "|" << qty << " " << (qty > 0 ? 1 : 0);
                        bookLines.push_back(newLine.str());
                    } else {
                        bookLines.push_back(line);
                    }
                } else {
                    bookLines.push_back(line);
                }
            }
        }
        bookIn.close();
    }
    
    if (!bookFound) {
        return false; // Book not found
    }
    
    if (!bookAvailable) {
        return false; // Book not available (quantity 0)
    }
    
    // Check if member exists
    ifstream memberIn("members.txt");
    bool memberFound = false;
    
    if (memberIn.is_open()) {
        while (getline(memberIn, line)) {
            if (!line.empty()) {
                stringstream ss(line);
                int id;
                string n, d, c;
                char delimiter;
                
                ss >> id >> delimiter;
                getline(ss, n, '|');
                getline(ss, d, '|');
                getline(ss, c, '|');
                
                if (id == memberId) {
                    memberFound = true;
                    break;
                }
            }
        }
        memberIn.close();
    }
    
    if (!memberFound) {
        return false; // Member not found
    }
    
    // Check if already issued
    ifstream issuesIn("issues.txt");
    if (issuesIn.is_open()) {
        while (getline(issuesIn, line)) {
            if (!line.empty()) {
                string mName, bTitle, ret;
                int mId, bId;
                
                size_t pos1 = line.find('|');
                size_t pos2 = line.find('|', pos1 + 1);
                size_t pos3 = line.find('|', pos2 + 1);
                size_t pos4 = line.find('|', pos3 + 1);
                size_t pos5 = line.find('|', pos4 + 1);
                
                if (pos1 != string::npos) {
                    mName = line.substr(0, pos1);
                    mId = stoi(line.substr(pos1 + 1, pos2 - pos1 - 1));
                    bTitle = line.substr(pos2 + 1, pos3 - pos2 - 1);
                    bId = stoi(line.substr(pos3 + 1, pos4 - pos3 - 1));
                    ret = line.substr(pos4 + 1);
                    
                    if (mId == memberId && bId == bookId && ret == "false") {
                        issuesIn.close();
                        return false; // Already issued
                    }
                }
            }
        }
        issuesIn.close();
    }
    
    // Update books.txt with decreased quantity
    ofstream bookOut("books.txt");
    if (bookOut.is_open()) {
        for (size_t i = 0; i < bookLines.size(); i++) {
            bookOut << bookLines[i] << endl;
        }
        bookOut.close();
    }
    
    // Add to issues.txt
    ofstream issuesFile("issues.txt", ios::app);
    if (!issuesFile.is_open()) return false;
    
    string issueDate = getCurrentDate();
    issuesFile << memberName << "|" << memberId << "|" << bookTitle << "|" << bookId << "|" << issueDate << "|false" << endl;
    issuesFile.close();
    
    return true;
}

bool returnBookFromFile(int memberId, int bookId) {
    // Update issues.txt
    ifstream inFile("issues.txt");
    vector<string> issuesLines;
    string line;
    bool found = false;
    string memberName, bookTitle, issueDate;
    
    if (inFile.is_open()) {
        while (getline(inFile, line)) {
            if (!line.empty()) {
                string mName, bTitle, ret;
                int mId, bId;
                
                size_t pos1 = line.find('|');
                size_t pos2 = line.find('|', pos1 + 1);
                size_t pos3 = line.find('|', pos2 + 1);
                size_t pos4 = line.find('|', pos3 + 1);
                size_t pos5 = line.find('|', pos4 + 1);
                
                if (pos1 != string::npos) {
                    mName = line.substr(0, pos1);
                    mId = stoi(line.substr(pos1 + 1, pos2 - pos1 - 1));
                    bTitle = line.substr(pos2 + 1, pos3 - pos2 - 1);
                    bId = stoi(line.substr(pos3 + 1, pos4 - pos3 - 1));
                    
                    if (pos5 != string::npos) {
                        issueDate = line.substr(pos4 + 1, pos5 - pos4 - 1);
                        ret = line.substr(pos5 + 1);
                    } else {
                        ret = line.substr(pos4 + 1);
                    }
                    
                    if (mId == memberId && bId == bookId && ret == "false") {
                        found = true;
                        memberName = mName;
                        bookTitle = bTitle;
                        stringstream newLine;
                        newLine << mName << "|" << mId << "|" << bTitle << "|" << bId << "|" << issueDate << "|true";
                        issuesLines.push_back(newLine.str());
                    } else {
                        issuesLines.push_back(line);
                    }
                }
            }
        }
        inFile.close();
    }
    
    if (!found) {
        return false;
    }
    
    // Write updated issues
    ofstream outFile("issues.txt");
    if (outFile.is_open()) {
        for (size_t i = 0; i < issuesLines.size(); i++) {
            outFile << issuesLines[i] << endl;
        }
        outFile.close();
    }
    
    // Update book quantity in books.txt
    ifstream bookIn("books.txt");
    vector<string> bookLines;
    
    if (bookIn.is_open()) {
        while (getline(bookIn, line)) {
            if (!line.empty()) {
                stringstream ss(line);
                int id, qty, avail;
                string t, a, c;
                char delimiter;
                
                ss >> id >> delimiter;
                getline(ss, t, '|');
                getline(ss, a, '|');
                getline(ss, c, '|');
                ss >> qty >> avail;
                
                if (id == bookId) {
                    qty++;
                    stringstream newLine;
                    newLine << id << "|" << t << "|" << a << "|" << c << "|" << qty << " " << (qty > 0 ? 1 : 0);
                    bookLines.push_back(newLine.str());
                } else {
                    bookLines.push_back(line);
                }
            }
        }
        bookIn.close();
        
        ofstream bookOut("books.txt");
        if (bookOut.is_open()) {
            for (size_t i = 0; i < bookLines.size(); i++) {
                bookOut << bookLines[i] << endl;
            }
            bookOut.close();
        }
    }
    
    return true;
}

// ========== GET DATA FUNCTIONS ==========
string getAllBooksJSON() {
    ifstream file("books.txt");
    stringstream result;
    result << "{\"status\":\"success\",\"data\":[";
    
    if (file.is_open()) {
        string line;
        bool first = true;
        
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            stringstream ss(line);
            int id, quantity, available;
            string title, author, category;
            char delimiter;
            
            ss >> id >> delimiter;
            getline(ss, title, '|');
            getline(ss, author, '|');
            getline(ss, category, '|');
            ss >> quantity >> available;
            
            if (!first) result << ",";
            first = false;
            
            result << "{"
                   << "\"id\":" << id << ","
                   << "\"title\":\"" << title << "\","
                   << "\"author\":\"" << author << "\","
                   << "\"category\":\"" << category << "\","
                   << "\"quantity\":" << quantity
                   << "}";
        }
        file.close();
    }
    
    result << "]}";
    return result.str();
}

string getAllMembersJSON() {
    ifstream file("members.txt");
    stringstream result;
    result << "{\"status\":\"success\",\"data\":[";
    
    if (file.is_open()) {
        string line;
        bool first = true;
        
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            stringstream ss(line);
            int id;
            string name, dept, contact;
            char delimiter;
            
            ss >> id >> delimiter;
            getline(ss, name, '|');
            getline(ss, dept, '|');
            getline(ss, contact, '|');
            
            if (!first) result << ",";
            first = false;
            
            result << "{"
                   << "\"id\":" << id << ","
                   << "\"name\":\"" << name << "\","
                   << "\"department\":\"" << dept << "\","
                   << "\"contact\":\"" << contact << "\""
                   << "}";
        }
        file.close();
    }
    
    result << "]}";
    return result.str();
}

string getAllIssuesJSON() {
    ifstream file("issues.txt");
    stringstream result;
    result << "{\"status\":\"success\",\"data\":[";
    
    if (file.is_open()) {
        string line;
        bool first = true;
        
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            string memberName, bookTitle, issueDate, returned;
            int memberId, bookId;
            
            size_t pos1 = line.find('|');
            size_t pos2 = line.find('|', pos1 + 1);
            size_t pos3 = line.find('|', pos2 + 1);
            size_t pos4 = line.find('|', pos3 + 1);
            size_t pos5 = line.find('|', pos4 + 1);
            
            if (pos1 != string::npos) {
                memberName = line.substr(0, pos1);
                memberId = stoi(line.substr(pos1 + 1, pos2 - pos1 - 1));
                bookTitle = line.substr(pos2 + 1, pos3 - pos2 - 1);
                bookId = stoi(line.substr(pos3 + 1, pos4 - pos3 - 1));
                
                if (pos5 != string::npos) {
                    issueDate = line.substr(pos4 + 1, pos5 - pos4 - 1);
                    returned = line.substr(pos5 + 1);
                } else {
                    returned = line.substr(pos4 + 1);
                }
            }
            
            if (!first) result << ",";
            first = false;
            
            result << "{"
                   << "\"memberName\":\"" << memberName << "\","
                   << "\"memberId\":" << memberId << ","
                   << "\"bookTitle\":\"" << bookTitle << "\","
                   << "\"bookId\":" << bookId << ","
                   << "\"returned\":" << (returned == "true" ? "true" : "false")
                   << "}";
        }
        file.close();
    }
    
    result << "]}";
    return result.str();
}

// ========== MAIN ==========
int main() {
    string input;
    getline(cin, input);
    
    string action = getJsonValue(input, "action");
    
    if (action == "getAllBooks") {
        cout << getAllBooksJSON();
    }
    else if (action == "getAllMembers") {
        cout << getAllMembersJSON();
    }
    else if (action == "getAllIssues") {
        cout << getAllIssuesJSON();
    }
    else if (action == "addBook") {
        string idStr = getJsonValue(input, "id");
        string title = getJsonValue(input, "title");
        string author = getJsonValue(input, "author");
        string category = getJsonValue(input, "category");
        string qtyStr = getJsonValue(input, "quantity");
        
        if (idStr.empty() || title.empty() || author.empty() || category.empty() || qtyStr.empty()) {
            cout << "{\"status\":\"error\",\"message\":\"Missing required fields\"}";
            return 0;
        }
        
        int id = stoi(idStr);
        int quantity = stoi(qtyStr);
        
        if (addBookToFile(id, title, author, category, quantity)) {
            cout << "{\"status\":\"success\",\"message\":\"Book added successfully\"}";
        } else {
            cout << "{\"status\":\"error\",\"message\":\"Book ID already exists\"}";
        }
    }
    else if (action == "addMember") {
        string idStr = getJsonValue(input, "id");
        string name = getJsonValue(input, "name");
        string dept = getJsonValue(input, "department");
        string contact = getJsonValue(input, "contact");
        
        if (idStr.empty() || name.empty() || dept.empty() || contact.empty()) {
            cout << "{\"status\":\"error\",\"message\":\"Missing required fields\"}";
            return 0;
        }
        
        int id = stoi(idStr);
        
        if (addMemberToFile(id, name, dept, contact)) {
            cout << "{\"status\":\"success\",\"message\":\"Member added successfully\"}";
        } else {
            cout << "{\"status\":\"error\",\"message\":\"Member ID already exists\"}";
        }
    }
    else if (action == "issueBook") {
        string memberIdStr = getJsonValue(input, "memberId");
        string memberName = getJsonValue(input, "memberName");
        string bookIdStr = getJsonValue(input, "bookId");
        string bookTitle = getJsonValue(input, "bookTitle");
        
        if (memberIdStr.empty() || memberName.empty() || bookIdStr.empty() || bookTitle.empty()) {
            cout << "{\"status\":\"error\",\"message\":\"Missing required fields\"}";
            return 0;
        }
        
        int memberId = stoi(memberIdStr);
        int bookId = stoi(bookIdStr);
        
        if (issueBookToFile(memberId, memberName, bookId, bookTitle)) {
            cout << "{\"status\":\"success\",\"message\":\"Book issued successfully\"}";
        } else {
            cout << "{\"status\":\"error\",\"message\":\"Cannot issue book - check if book exists, has quantity, member exists, or already issued\"}";
        }
    }
    else if (action == "returnBook") {
        string memberIdStr = getJsonValue(input, "memberId");
        string bookIdStr = getJsonValue(input, "bookId");
        
        if (memberIdStr.empty() || bookIdStr.empty()) {
            cout << "{\"status\":\"error\",\"message\":\"Missing required fields\"}";
            return 0;
        }
        
        int memberId = stoi(memberIdStr);
        int bookId = stoi(bookIdStr);
        
        if (returnBookFromFile(memberId, bookId)) {
            cout << "{\"status\":\"success\",\"message\":\"Book returned successfully\"}";
        } else {
            cout << "{\"status\":\"error\",\"message\":\"No active issue found for this member and book\"}";
        }
    }
    else {
        cout << "{\"status\":\"error\",\"message\":\"Unknown action\"}";
    }
    
    return 0;
}