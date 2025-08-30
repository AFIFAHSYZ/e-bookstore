#include "book.h"
#include "DBconnection.h"
#include <iostream>
#include <exception>
#include <iomanip>
#include <sstream>
using namespace std;


std::string formatDateToString(const std::tm& date) {
    std::ostringstream oss;
    oss << std::put_time(&date, "%Y-%m-%d");
    return oss.str();
}

book::book() {
    ISBN = "";
    bookName = "";
    bookAuthor = "";
    bookDesc = "";
    bookQuantity = 0;
    datePublish = { 0 };
    bookPrice = 0.0;
}
book::book(std::string ISBN, std::string bookName, std::string bookAuthor, std::string bookDesc, int bookQuantity, std::tm datePublish, double bookPrice) {
    this->ISBN = ISBN;
    this->bookName = bookName;
    this->bookAuthor = bookAuthor;
    this->bookDesc = bookDesc;
    this->bookQuantity = bookQuantity;
    this->datePublish = datePublish;
    this->bookPrice = bookPrice;

}
//	book(std::string ISBN, std::string bookName, std::string bookAuthor, std::string bookDesc, int bookQuantity, std::tm datePublish, double bookPrice );


void book::insert() {
    DBConnection db;

    db.prepareStatement("INSERT INTO book (ISBN, bookName, bookAuthor, bookDesc, bookQuantity, datePublish, bookPrice) VALUES (?, ?, ?, ?, ?, ?, ?)");

    db.stmt->setString(1, ISBN);
    db.stmt->setString(2, bookName);
    db.stmt->setString(3, bookAuthor);
    db.stmt->setString(4, bookDesc);
    db.stmt->setInt(5, bookQuantity);
    string formattedDate = formatDateToString(datePublish);
    db.stmt->setString(6, formattedDate);
    db.stmt->setDouble(7, bookPrice);

    db.QueryStatement();
}

void book::updateName() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE book SET bookName=? WHERE ISBN=?");
        db.stmt->setString(1, bookName);
        db.stmt->setString(2, ISBN);
        cout << "Updating bookName to - " << bookName << endl;

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

void book::updateAuthor() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE book SET bookAuthor=? WHERE ISBN=?");
        db.stmt->setString(1, bookAuthor);
        db.stmt->setString(2, ISBN);
        cout << "Updating bookAuthor to - " << bookAuthor << endl;

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

void book::updateDesc() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE book SET bookDesc=? WHERE ISBN=?");
        db.stmt->setString(1, bookDesc);
        db.stmt->setString(2, ISBN);
        cout << "Updating bookDesc to - " << bookDesc << endl;  // Debug statement

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

void book::updateQuantity() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE book SET bookQuantity=? WHERE ISBN=?");
        db.stmt->setInt(1, bookQuantity);
        db.stmt->setString(2, ISBN);

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

std::string book::formatDateToString(const tm& date) {
    std::ostringstream oss;
    oss << std::put_time(&date, "%Y-%m-%d");
    return oss.str();
}

void book::updateDate() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE book SET datePublish=? WHERE ISBN=?");
        db.stmt->setString(1, formatDateToString(datePublish));
        db.stmt->setString(2, ISBN);

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

void book::updatePrice() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE book SET bookPrice=? WHERE ISBN=?");
        db.stmt->setDouble(1, bookPrice);
        db.stmt->setString(2, ISBN);

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

void book::remove() {
    DBConnection db;

    try {
        db.prepareStatement("DELETE FROM book WHERE ISBN = ?");
        db.stmt->setString(1, ISBN);
        db.QueryStatement();
        cout << "Book removed successfully!" << endl;
    }
    catch (const sql::SQLException& e) {
        cerr << "# ERR: SQLException in " << __FILE__;
        cerr << "(" << __FUNCTION__ << ") on line " << __LINE__ << endl;
        cerr << "# ERR: " << e.what();
        cerr << " (MySQL error code: " << e.getErrorCode();
        cerr << ", SQLState: " << e.getSQLState() << " )" << endl;
    }
    catch (const exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }

}

void book::updateQtty(int quantity) {
    DBConnection db;
    try {
        int currentQuantity = 0;
        db.prepareStatement("SELECT bookQuantity FROM book WHERE ISBN=?");
        db.stmt->setString(1, ISBN);
        db.QueryResult();
        if (db.res->next()) {
            currentQuantity = db.res->getInt("bookQuantity");
        }
        else {
            cerr << "Book with ISBN " << ISBN << " not found." << endl;
            return;
        }

        int newQuantity = currentQuantity - quantity;
        db.prepareStatement("UPDATE book SET bookQuantity=? WHERE ISBN=?");
        db.stmt->setInt(1, newQuantity);
        db.stmt->setString(2, ISBN);
        db.QueryStatement();

        cout << "Book quantity updated successfully!" << endl;
    }
    catch (const sql::SQLException& e) {
        cerr << "# ERR: SQLException in " << __FILE__ << " on line " << __LINE__ << endl;
        cerr << "# ERR: " << e.what() << " (MySQL error code: " << e.getErrorCode() << ", SQLState: " << e.getSQLState() << " )" << endl;
    }
    catch (const exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }
}

bool book::fetchDetails() {
    DBConnection db;
    try {
        db.prepareStatement("SELECT * FROM book WHERE ISBN=?");
        db.stmt->setString(1, ISBN);
        db.QueryResult();
        if (db.res->next()) {
            bookName = db.res->getString("bookName");
            bookAuthor = db.res->getString("bookAuthor");
            bookDesc = db.res->getString("bookDesc");
            bookQuantity = db.res->getInt("bookQuantity");
            datePublish = {}; // Handle date conversion appropriately
            bookPrice = db.res->getDouble("bookPrice");
            return true;
        }
        else {
            cerr << "Book with ISBN " << ISBN << " not found." << endl;
            return false;
        }
    }
    catch (const std::exception& e) {
        cerr << "Fetch details error: " << e.what() << endl;
        return false;
    }
}

book::book(const std::string& ISBN) : ISBN(ISBN) {
    fetchDetails();
}

book::~book() {

}