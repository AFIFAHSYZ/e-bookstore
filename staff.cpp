#include "staff.h"
#include "DBConnection.h"
#include <ctime>
#include <iostream>
#include <vector>
#include <string>
#include <iomanip> 

using namespace std;

staff::staff() {
    staffID = "";
    staffName = "";
    staffHp = "";
    staffPassword = "";
    manID = "";

}
staff::staff(std::string staffID, std::string staffName ,std::string staffHp, std::string staffPassword, std::string manID)
{
    this->staffID = staffID;
    this->staffName = staffName;
    this->staffHp = staffHp;
    this->staffPassword = staffPassword;
    this->manID = manID;
}
bool staff::login() {
    try {
        DBConnection db;
        db.prepareStatement("SELECT * FROM staff WHERE staffID=? AND staffPassword=?");
        db.stmt->setString(1, staffID);
        db.stmt->setString(2, staffPassword);
        db.QueryResult();

        if (db.res->rowsCount() == 1) {
            if (db.res->next()) {
                staffID = db.res->getString("staffID");
                staffName = db.res->getString("staffName");
                staffPassword = db.res->getString("staffPassword");
                staffHp = db.res->getString("staffHp");
            }
            return true;
        }
        else {
            return false;
        }
    }
    catch (const std::exception& e) {
        cerr << "Login error: " << e.what() << endl;
        return false;
    }
}

void staff::insert() {
    DBConnection db;

    // Prepare SQL statement for insertion
    db.prepareStatement("INSERT INTO staff (staffID, staffName, staffHp, staffPassword, AdminID) VALUES (?, ?, ?, ?, ?)");

    // Set parameters for the prepared statement
    db.stmt->setString(1, staffID);        // staffID
    db.stmt->setString(2, staffName);      // staffName
    db.stmt->setString(3, staffHp);        // staffHp
    db.stmt->setString(4, staffPassword);  // staffPassword
    db.stmt->setString(5, manID);          // manID


    // Execute the prepared statement
    db.QueryStatement();
}

void staff::updateHp() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE staff SET staffHp=? WHERE staffID=?");
        db.stmt->setString(1, staffHp);
        db.stmt->setString(2, staffID);

        std::cout << "Executing query: UPDATE staff SET staffHp=" << staffHp << " WHERE staffID=" << staffID << std::endl;
        db.QueryStatement();
    }
    catch (const std::exception& e) {
        std::cerr << "Update error: " << e.what() << std::endl;
    }
}

void staff::updatePw() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE staff SET staffPassword=? WHERE staffID=?");
        db.stmt->setString(1, staffPassword);
        db.stmt->setString(2, staffID);

        std::cout << "Executing query: UPDATE staff SET staffPassword=" << staffPassword << " WHERE staffID=" << staffID << std::endl;
        db.QueryStatement();
    }
    catch (const std::exception& e) {
        std::cerr << "Update error: " << e.what() << std::endl;
    }
}

void staff::remove() {
    DBConnection db;

    try {
        db.prepareStatement("DELETE FROM staff WHERE staffID = ?");
        db.stmt->setString(1, staffID);
        db.QueryStatement();
        cout << "Staff member removed successfully!" << endl;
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

void staff::saleMonthly() {
    try {
        DBConnection db;
        db.prepareStatement(
            "SELECT DATE_FORMAT(orderDate, '%Y-%m') as month, SUM(total) as totalSales "
            "FROM custorder "
            "GROUP BY month "
            "ORDER BY month DESC"
        );
        db.QueryResult();

        std::cout << "Total Sales by Month:" << std::endl;
        while (db.res->next()) {
            std::cout << "-------------------------" << std::endl;
            std::cout << "Month: " << db.res->getString("month") << std::endl;
            std::cout << "Total Sales: $" << db.res->getDouble("totalSales") << std::endl;
            std::cout << "-------------------------" << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Sales Monthly Report error: " << e.what() << std::endl;
    }
}

void staff::authorReport() {
    try {
        DBConnection db;
        db.prepareStatement(
            "SELECT b.bookAuthor, SUM(co.quantity) as totalSold "
            "FROM book b "
            "JOIN custorder co ON b.ISBN = co.ISBN "
            "WHERE co.orderDate >= DATE_SUB(CURDATE(), INTERVAL 1 MONTH) "
            "GROUP BY b.bookAuthor "
            "ORDER BY totalSold DESC "
        );
        db.QueryResult();

        if (db.res->next()) {
            std::cout << "Top Author for the Last Month:" << std::endl;
            std::cout << "Author: " << db.res->getString("bookAuthor") << std::endl;
            std::cout << "Total Books Sold: " << db.res->getInt("totalSold") << std::endl;
            std::cout << "-------------------------" << std::endl;
        }
        else {
            std::cout << "No sales data found for the last month." << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Author Report error: " << e.what() << std::endl;
    }
}

void staff::titleReport() {
    try {
        DBConnection db;
        db.prepareStatement(
            "SELECT b.bookName, b.ISBN, b.bookAuthor, b.bookPrice, SUM(co.quantity) as totalSold "
            "FROM book b "
            "JOIN custorder co ON b.ISBN = co.ISBN "
            "WHERE co.orderDate >= DATE_SUB(CURDATE(), INTERVAL 1 MONTH) "
            "GROUP BY b.bookName, b.ISBN, b.bookAuthor, b.bookPrice "
            "ORDER BY totalSold DESC "
            "LIMIT 10"
        );
        db.QueryResult();

        if (db.res->next()) {
            std::cout << "Top 10 Best Selling Titles for the Last Month:\N" << std::endl;
            do {
                std::cout << "Title: " << db.res->getString("bookName") << std::endl;
                std::cout << "ISBN: " << db.res->getString("ISBN") << std::endl;
                std::cout << "Author: " << db.res->getString("bookAuthor") << std::endl;
                std::cout << "Price: $" << db.res->getDouble("bookPrice") << std::endl;
                std::cout << "Total Sold: " << db.res->getInt("totalSold") << std::endl;
                std::cout << "-------------------------" << std::endl;
            } while (db.res->next());
        }
        else {
            std::cout << "No sales data found for the last month." << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Title Report error: " << e.what() << std::endl;
    }
}

void staff::viewHist(const std::string& custID) {
    try {
        DBConnection db;
        db.prepareStatement("SELECT co.orderID, co.orderDate, co.total, b.ISBN, co.quantity, b.bookPrice "
            "FROM custOrder co "
            "JOIN book b ON co.ISBN = b.ISBN "
            "WHERE co.custID=?");
        db.stmt->setString(1, custID);
        db.QueryResult();

        bool ordersFound = false;

        // Print table header
        std::cout << std::left << std::setw(10) << "Order ID"
            << std::setw(15) << "Order Date"
            << std::setw(15) << "ISBN"
            << std::setw(10) << "Quantity"
            << std::setw(10) << "Price"
            << std::setw(15) << "Total Amount" << std::endl;
        std::cout << std::string(75, '-') << std::endl; // Separator

        // Print table rows
        while (db.res->next()) {
            ordersFound = true;
            std::cout << std::left << std::setw(10) << db.res->getString("orderID")
                << std::setw(15) << db.res->getString("orderDate")
                << std::setw(15) << db.res->getString("ISBN")
                << std::setw(10) << db.res->getInt("quantity")
                << std::setw(10) << std::fixed << std::setprecision(2) << db.res->getDouble("bookPrice")
                << std::setw(15) << std::fixed << std::setprecision(2) << db.res->getDouble("total") << std::endl;
        }

        if (!ordersFound) {
            std::cout << "No orders found for customer ID: " << custID << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "View Order error: " << e.what() << std::endl;
    }
}

staff::~staff() {

}
