#include "carts.h"
#include "DBConnection.h"
#include <iostream>
#include <exception>

using namespace std;

Carts::Carts() : cartID(0), custID(""), ISBN(""), bookPrice(0.0), qtty(0), totalcart(0.0) {}

Carts::Carts(int cartID, string custID, string ISBN, double bookPrice, int qtty, double totalAmount)
    : cartID(cartID), custID(custID), ISBN(ISBN), bookPrice(bookPrice), qtty(qtty), totalcart(totalAmount) {}

// Insert a new cart item into the database
void Carts::insert() {
    try {
        DBConnection db;
        db.prepareStatement("INSERT INTO carts (custID, ISBN, qtty, bookPrice, totalcart) VALUES (?, ?, ?, ?, ?)");

        // Set parameters for the prepared statement
        db.stmt->setString(1, custID);
        db.stmt->setString(2, ISBN);
        db.stmt->setInt(3, qtty);
        db.stmt->setDouble(4, bookPrice);
        db.stmt->setDouble(5, totalcart);

        db.QueryStatement();
    }
    catch (const sql::SQLException& e) {
        cerr << "# ERR: SQLException in " << __FILE__ << " on line " << __LINE__ << endl;
        cerr << "# ERR: " << e.what() << " (MySQL error code: " << e.getErrorCode() << ", SQLState: " << e.getSQLState() << " )" << endl;
    }
    catch (const exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }
}

void Carts::setTotalcart(double totalcart) {
    this->totalcart = totalcart;
}

// Update the quantity of a cart item
void Carts::updateQtty(string ISBN) {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE carts SET qtty=? WHERE ISBN=? AND custID=?");
        db.stmt->setInt(1, qtty);
        db.stmt->setString(2, ISBN);
        db.stmt->setString(3, custID);

        db.QueryStatement();
    }
    catch (const sql::SQLException& e) {
        cerr << "# ERR: SQLException in " << __FILE__ << " on line " << __LINE__ << endl;
        cerr << "# ERR: " << e.what() << " (MySQL error code: " << e.getErrorCode() << ", SQLState: " << e.getSQLState() << " )" << endl;
    }
    catch (const exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }
}

// Remove a cart item from the database
void Carts::remove(string ISBN) {
    try {
        DBConnection db;
        db.prepareStatement("DELETE FROM carts WHERE ISBN = ? AND custID = ?");
        db.stmt->setString(1, ISBN);
        db.stmt->setString(2, custID);

        db.QueryStatement();
        cout << "Item removed successfully!" << endl;
    }
    catch (const sql::SQLException& e) {
        cerr << "# ERR: SQLException in " << __FILE__ << " on line " << __LINE__ << endl;
        cerr << "# ERR: " << e.what() << " (MySQL error code: " << e.getErrorCode() << ", SQLState: " << e.getSQLState() << " )" << endl;
    }
    catch (const exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }
}

//double getTotalAmountFromCart(const string& custID) {
//        
//    double totalcart = 0.0;
//        try {
//            DBConnection db;
//            db.prepareStatement("SELECT totalcart FROM carts WHERE custID=?");
//            db.stmt->setString(1, custID);
//            db.QueryResult();
//
//            if (db.res->next()) {
//                totalcart = db.res->getDouble("totalcart");
//            }
//        }
//        catch (const sql::SQLException& e) {
//            cerr << "# ERR: SQLException in " << __FILE__ << " on line " << __LINE__ << endl;
//            cerr << "# ERR: " << e.what() << " (MySQL error code: " << e.getErrorCode() << ", SQLState: " << e.getSQLState() << " )" << endl;
//        }
//        catch (const exception& e) {
//            cerr << "Exception: " << e.what() << endl;
//        }
//        return totalcart;
//    }


void Carts::setCustID(const string& custID) {
    this->custID = custID;
}

void Carts::setISBN(const string& ISBN) {
    this->ISBN = ISBN;
}

void Carts::setBookPrice(double bookPrice) {
    this->bookPrice = bookPrice;
}

void Carts::setQtty(int qtty) {
    this->qtty = qtty;
}


// Destructor
Carts::~Carts() {}
