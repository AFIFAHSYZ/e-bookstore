#include "Account.h"
#include <ctime>
#include "DBConnection.h"
#include <iostream>
#include <vector>
#include <string>
#include <iomanip> 

using namespace std;

Account::Account() {
    // Initialize
    custID = "";
    custName = "";
    custAddress = "";
    custEmail = "";
    custHp = "0";
    custBalance = 0.0;
}

Account::Account(std::string custID, std::string custName, std::string custAddress, std::string custPassword, std::string custEmail, std::string custHp, double custBalance) {
    this->custID = custID;
    this->custName = custName;
    this->custAddress = custAddress;
    this->custEmail = custEmail;
    this->custHp = custHp;
    this->custBalance = custBalance;
    this->custPassword = custPassword;
}

bool Account::login() {
    try {
        DBConnection db;
        db.prepareStatement("SELECT * FROM customer WHERE custID=? AND custPassword=?");
        db.stmt->setString(1, custID);
        db.stmt->setString(2, custPassword);
        db.QueryResult();

        if (db.res->rowsCount() == 1) {
            if (db.res->next()) {
                custID = db.res->getString("custID");
                custName = db.res->getString("custName");
                custPassword = db.res->getString("custPassword");
                custEmail = db.res->getString("custEmail");
                custAddress = db.res->getString("custAddress");
                custBalance = db.res->getDouble("custBalance");
                custHp = db.res->getString("custHp");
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

void Account::insert() {
    try {
        DBConnection db;
        cout << "Attempting to insert account into the database..." << endl;

        db.prepareStatement("INSERT INTO customer (custID, custName, custAddress, custHp, custPassword, custEmail, custBalance) VALUES (?, ?, ?, ?, ?, ?, ?)");
        db.stmt->setString(1, custID);
        db.stmt->setString(2, custName);
        db.stmt->setString(3, custAddress);
        db.stmt->setString(4, custHp);
        db.stmt->setString(5, custPassword);
        db.stmt->setString(6, custEmail);
        db.stmt->setDouble(7, custBalance);

        db.QueryStatement();

        cout << "Account insertion completed." << endl;
    }
    catch (const std::exception& e) {
        cerr << "Insert error: " << e.what() << endl;
    }
}

void Account::remove() {
    try {
        DBConnection db;
        db.prepareStatement("DELETE FROM customer WHERE custID=?");
        db.stmt->setString(1, custID);
        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Remove error: " << e.what() << endl;
    }
}

void Account::addBalance(double amount) {
    try {
        custBalance += amount; // Update the balance with the new amount

        DBConnection db;
        db.prepareStatement("UPDATE customer SET custBalance=? WHERE custID=?");
        db.stmt->setDouble(1, custBalance);
        db.stmt->setString(2, custID);

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

double Account::getBalance() const {
    return custBalance;
}

void Account::viewBooks() {
    try {
        DBConnection db;
        db.prepareStatement("SELECT ISBN, bookName, bookAuthor, bookDesc, bookQuantity, bookPrice, datePublish FROM book");
        db.QueryResult();

        vector<string> ISBNs, bookNames, bookAuthors, bookDescs, datePublishes;
        vector<int> bookQuantities;
        vector<double> bookPrices;

        while (db.res->next()) {
            ISBNs.push_back(db.res->getString("ISBN"));
            bookNames.push_back(db.res->getString("bookName"));
            bookAuthors.push_back(db.res->getString("bookAuthor"));
            string desc = db.res->getString("bookDesc");
            if (desc.size() > 20) desc = desc.substr(0, 17) + "..."; // Truncate long descriptions
            bookDescs.push_back(desc);
            bookQuantities.push_back(db.res->getInt("bookQuantity"));
            bookPrices.push_back(db.res->getDouble("bookPrice"));
            datePublishes.push_back(db.res->getString("datePublish"));
        }

        if (ISBNs.empty()) {
            cout << "No books found." << endl;
        }
        else {
            // Print table header
            cout << left << setw(15) << "ISBN"
                << left << setw(20) << "Book Name"
                << left << setw(15) << "Author"
                << left << setw(25) << "Description"
                << left << setw(8) << "Qty"
                << left << setw(10) << "Price(RM)"
                << left << setw(15) << "Published Date"
                << endl;
            cout << string(110, '-') << endl; // Separator

            // Print table rows
            for (size_t i = 0; i < ISBNs.size(); ++i) {
                cout << left << setw(15) << ISBNs[i]
                    << left << setw(20) << bookNames[i]
                    << left << setw(15) << bookAuthors[i]
                    << left << setw(25) << bookDescs[i]
                    << left << setw(8) << bookQuantities[i]
                    << left << setw(10) << bookPrices[i]
                    << left << setw(15) << datePublishes[i]
                    << endl;
            }
        }
    }
    catch (const std::exception& e) {
        cerr << "View Books error: " << e.what() << endl;
    }
}

#include "Account.h"
#include "DBConnection.h"
#include <iostream>

double Account::getBookPrice(const std::string& ISBN) {
    double price = 0.0;

    try {
        DBConnection db;
        db.prepareStatement("SELECT bookPrice FROM book WHERE ISBN = ?");
        db.stmt->setString(1, ISBN);
        db.QueryResult();

        if (db.res->next()) {
            price = db.res->getDouble("bookPrice");
        }
        else {
            cerr << "Book with ISBN " << ISBN << " not found." << endl;
        }
    }
    catch (const sql::SQLException& e) {
        cerr << "# ERR: SQLException in " << __FILE__ << " on line " << __LINE__ << endl;
        cerr << "# ERR: " << e.what() << " (MySQL error code: " << e.getErrorCode() << ", SQLState: " << e.getSQLState() << " )" << endl;
    }
    catch (const std::exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }

    return price;
}

int Account::getBookQuantity(const std::string& ISBN) {
    int quantity = 0;

    try {
        DBConnection db;
        db.prepareStatement("SELECT bookQuantity FROM book WHERE ISBN = ?");
        db.stmt->setString(1, ISBN);
        db.QueryResult();

        if (db.res->next()) {
            quantity = db.res->getInt("bookQuantity");
        }
        else {
            cerr << "Book with ISBN " << ISBN << " not found." << endl;
        }
    }
    catch (const sql::SQLException& e) {
        cerr << "# ERR: SQLException in " << __FILE__ << " on line " << __LINE__ << endl;
        cerr << "# ERR: " << e.what() << " (MySQL error code: " << e.getErrorCode() << ", SQLState: " << e.getSQLState() << " )" << endl;
    }
    catch (const std::exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }

    return quantity;
}
void Account::updateName() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE customer SET custName=? WHERE custID=?");
        db.stmt->setString(1, custName);
        db.stmt->setString(2, custID);
        cout << "Updating custName to - " << custName << endl;

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

void Account::updateEmail() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE customer SET custEmail=? WHERE custID=?");
        db.stmt->setString(1, custEmail);
        db.stmt->setString(2, custID);
        cout << "Updating custEmail to - " << custEmail << endl;

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

void Account::updateAddress() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE customer SET custAddress=? WHERE custID=?");
        db.stmt->setString(1, custAddress);
        db.stmt->setString(2, custID);
        cout << "Updating custAddress to - " << custAddress << endl;

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

void Account::updateHp() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE customer SET custHp=? WHERE custID=?");
        db.stmt->setString(1, custHp);
        db.stmt->setString(2, custID);
        cout << "Updating custHp to - " << custHp << endl;

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

void Account::updatePw() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE customer SET custPassword=? WHERE custID=?");
        db.stmt->setString(1, custPassword);
        db.stmt->setString(2, custID);
        cout << "Updating custPw to - " << custPassword << endl;

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

void Account::getCustID(const std::string& ISBN) {
    DBConnection db;
    int quantity = 0;
    try {
        db.prepareStatement("SELECT qtty FROM book WHERE ISBN=?");
        db.stmt->setString(1, ISBN);
        db.QueryResult();

        if (quantity == 0) {
            cerr << "Book with ISBN " << ISBN << " not found or quantity is zero." << endl;
        }
    }
    catch (const sql::SQLException& e) {
        cerr << "# ERR: SQLException in " << __FILE__ << " on line " << __LINE__ << endl;
        cerr << "# ERR: " << e.what() << " (MySQL error code: " << e.getErrorCode() << ", SQLState: " << e.getSQLState() << " )" << endl;
    }
    catch (const std::exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }
}

void Account::orderBook(const std::string& custID, const std::string& ISBN, int quantity, double bookPrice) {
    try {
        DBConnection db;
        int currentQuantity = 0;

        // Check if the book is in stock and retrieve the current quantity
        db.prepareStatement("SELECT bookQuantity FROM book WHERE ISBN=?");
        db.stmt->setString(1, ISBN);
        db.QueryResult();

        if (db.res->next()) {
            currentQuantity = db.res->getInt("bookQuantity");
            std::cout << "Current quantity of ISBN " << ISBN << " is " << currentQuantity << std::endl;
        }
        else {
            std::cerr << "Book with ISBN " << ISBN << " not found." << std::endl;
            return;
        }

        // Check if there is enough quantity
        if (currentQuantity < quantity) {
            std::cerr << "Book in stock is not enough. Please reduce the quantity." << std::endl;
            return;
        }

        // Insert order
        db.prepareStatement("INSERT INTO custOrder (custID, ISBN, orderDate, bookPrice, quantity, total) VALUES (?, ?, NOW(), ?, ?, ?)");
        db.stmt->setString(1, custID);
        db.stmt->setString(2, ISBN);
        db.stmt->setDouble(3, bookPrice);
        db.stmt->setInt(4, quantity);
        db.stmt->setDouble(5, bookPrice * quantity);
        db.stmt->executeUpdate();  // Correct method to execute the update
        std::cout << "Order placed successfully for ISBN " << ISBN << std::endl;

        // Update book quantity
        updateQtty(ISBN, quantity);
    }
    catch (const sql::SQLException& e) {
        std::cerr << "# ERR: SQLException in " << __FILE__;
        std::cerr << "(" << __FUNCTION__ << ") on line " << __LINE__ << std::endl;
        std::cerr << "# ERR: " << e.what();
        std::cerr << " (MySQL error code: " << e.getErrorCode();
        std::cerr << ", SQLState: " << e.getSQLState() << " )" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
}

void Account::updateQtty(const std::string& ISBN, int quantity) {
    try {
        DBConnection db;
        int currentQuantity = 0;

        // Retrieve current quantity
        db.prepareStatement("SELECT bookQuantity FROM book WHERE ISBN=?");
        db.stmt->setString(1, ISBN);
        db.QueryResult();
        if (db.res->next()) {
            currentQuantity = db.res->getInt("bookQuantity");
            std::cout << "Retrieved current quantity for ISBN " << ISBN << ": " << currentQuantity << std::endl;
        }
        else {
            std::cerr << "Book with ISBN " << ISBN << " not found." << std::endl;
            return;
        }

        // Calculate new quantity
        int newQuantity = currentQuantity - quantity;
        if (newQuantity < 0) {
            std::cerr << "Error: New quantity cannot be negative. Current quantity: " << currentQuantity << ", requested: " << quantity << std::endl;
            return;
        }

        // Update the book quantity
        db.prepareStatement("UPDATE book SET bookQuantity=? WHERE ISBN=?");
        db.stmt->setInt(1, newQuantity);
        db.stmt->setString(2, ISBN);
        db.stmt->executeUpdate();  // Correct method to execute the update
        std::cout << "Book quantity updated successfully for ISBN " << ISBN << " to " << newQuantity << std::endl;
    }
    catch (const sql::SQLException& e) {
        std::cerr << "# ERR: SQLException in " << __FILE__ << " on line " << __LINE__ << std::endl;
        std::cerr << "# ERR: " << e.what() << " (MySQL error code: " << e.getErrorCode() << ", SQLState: " << e.getSQLState() << " )" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
}

void Account::viewOrder(const std::string& custID) {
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

void Account::viewCart(const std::string& custID) {
    try {
        DBConnection db;

        db.prepareStatement("SELECT ISBN, bookPrice, qtty FROM carts WHERE custID=?");
        db.stmt->setString(1, custID);
        db.QueryResult();

        bool ordersFound = false;

        // Print table header
        std::cout << std::left << std::setw(15) << "ISBN"
            << std::setw(10) << "Price"
            << std::setw(10) << "Quantity"
            << std::setw(15) << "Total" << std::endl;
        std::cout << "---------------------------------------------------" << std::endl;

        while (db.res->next()) {
            ordersFound = true;
            std::string isbn = db.res->getString("ISBN");
            double bookPrice = db.res->getDouble("bookPrice");
            int quantity = db.res->getInt("qtty");
            double total = bookPrice * quantity;

            std::cout << std::left << std::setw(15) << isbn
                << std::setw(10) << bookPrice
                << std::setw(10) << quantity
                << std::setw(15) << total << std::endl;
        }

        if (!ordersFound) {
            std::cout << "No orders found for customer ID: " << custID << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "View Cart error: " << e.what() << std::endl;
    }
}

void Account::buyAll(const std::string& custID) {
    try {
        DBConnection db;
        db.prepareStatement("SELECT ISBN, bookPrice, qtty FROM carts WHERE custID=?");
        db.stmt->setString(1, custID);
        db.QueryResult();

        bool ordersFound = false;
        double totalCost = 0;

        std::vector<std::tuple<std::string, double, int>> cartItems;

        // Retrieve all cart items first
        while (db.res->next()) {
            ordersFound = true;
            std::string ISBN = db.res->getString("ISBN");
            double bookPrice = db.res->getDouble("bookPrice");
            int quantity = db.res->getInt("qtty");
            cartItems.push_back(std::make_tuple(ISBN, bookPrice, quantity));
        }

        if (!ordersFound) {
            std::cout << "No items in the cart to purchase." << std::endl;
            return;
        }

        for (const auto& item : cartItems) {
            std::string ISBN;
            double bookPrice;
            int quantity;
            std::tie(ISBN, bookPrice, quantity) = item;
            totalCost += bookPrice * quantity;

            // Check if the book is in stock and retrieve the current quantity
            db.prepareStatement("SELECT bookQuantity FROM book WHERE ISBN=?");
            db.stmt->setString(1, ISBN);
            db.QueryResult();

            int currentQuantity = 0;
            if (db.res->next()) {
                currentQuantity = db.res->getInt("bookQuantity");
                std::cout << "Current quantity of ISBN " << ISBN << " is " << currentQuantity << std::endl;
            }
            else {
                std::cerr << "Book with ISBN " << ISBN << " not found." << std::endl;
                return;
            }

            // Check if there is enough quantity
            if (currentQuantity < quantity) {
                std::cerr << "Book in stock is not enough. Please reduce the quantity." << std::endl;
                return;
            }

            // Insert order
            db.prepareStatement("INSERT INTO custOrder (custID, ISBN, orderDate, bookPrice, quantity, total) VALUES (?, ?, NOW(), ?, ?, ?)");
            db.stmt->setString(1, custID);
            db.stmt->setString(2, ISBN);
            db.stmt->setDouble(3, bookPrice);
            db.stmt->setInt(4, quantity);
            db.stmt->setDouble(5, bookPrice * quantity);
            db.stmt->executeUpdate();
            std::cout << "Order placed successfully for ISBN " << ISBN << std::endl;

            // Update book quantity
            updateQtty(ISBN, quantity);
        }

        std::cout << "Total cost of all books in cart: " << totalCost << std::endl;

        // Clear the cart
        db.prepareStatement("DELETE FROM carts WHERE custID=?");
        db.stmt->setString(1, custID);
        db.stmt->executeUpdate();

        std::cout << "All books purchased successfully and cart is cleared." << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Buy All error: " << e.what() << std::endl;
    }
}

void Account::orderCartBook(const std::string& custID) {
    try {
        std::string ISBN;
        std::cout << "Enter ISBN of the book you want to buy: ";
        std::cin >> ISBN;

        DBConnection db;
        db.prepareStatement("SELECT bookPrice, qtty FROM carts WHERE custID=? AND ISBN=?");
        db.stmt->setString(1, custID);
        db.stmt->setString(2, ISBN);
        db.QueryResult();

        if (!db.res->next()) {
            std::cout << "No book with ISBN " << ISBN << " found in the cart." << std::endl;
            return;
        }

        double bookPrice = db.res->getDouble("bookPrice");
        int cartQuantity = db.res->getInt("qtty");

        db.prepareStatement("SELECT bookQuantity FROM book WHERE ISBN=?");
        db.stmt->setString(1, ISBN);
        db.QueryResult();

        if (!db.res->next()) {
            std::cerr << "Book with ISBN " << ISBN << " not found in inventory." << std::endl;
            return;
        }

        int stockQuantity = db.res->getInt("bookQuantity");
        if (stockQuantity < cartQuantity) {
            std::cerr << "Not enough stock for ISBN " << ISBN << ". Available: " << stockQuantity << ", Requested: " << cartQuantity << std::endl;
            return;
        }

        double totalCost = bookPrice * cartQuantity;
        std::cout << "Total cost for " << cartQuantity << " copies of book with ISBN " << ISBN << " is " << totalCost << std::endl;

        // Insert the order into custOrder table
        db.prepareStatement("INSERT INTO custOrder (custID, ISBN, orderDate, bookPrice, quantity, total) VALUES (?, ?, NOW(), ?, ?, ?)");
        db.stmt->setString(1, custID);
        db.stmt->setString(2, ISBN);
        db.stmt->setDouble(3, bookPrice);
        db.stmt->setInt(4, cartQuantity);
        db.stmt->setDouble(5, totalCost);
        db.stmt->executeUpdate();
        std::cout << "Order placed successfully for ISBN " << ISBN << std::endl;

        // Update book quantity in stock
        db.prepareStatement("UPDATE book SET bookQuantity = bookQuantity - ? WHERE ISBN=?");
        db.stmt->setInt(1, cartQuantity);  // Ensure to decrement by cartQuantity
        db.stmt->setString(2, ISBN);
        db.stmt->executeUpdate();

        // Remove item from cart
        db.prepareStatement("DELETE FROM carts WHERE custID=? AND ISBN=?");
        db.stmt->setString(1, custID);
        db.stmt->setString(2, ISBN);
        db.stmt->executeUpdate();

        std::cout << "Book purchased successfully and removed from the cart." << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
}

void Account::deductBalance(const std::string& custID, double amount) {
    try {
        custBalance -= amount; // Update the balance with the new amount

        DBConnection db;
        db.prepareStatement("UPDATE customer SET custBalance=? WHERE custID=?");
        db.stmt->setDouble(1, custBalance);
        db.stmt->setString(2, custID);

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}


Account::~Account() {

}
