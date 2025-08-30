#include "admin.h"
#include "DBconnection.h"
#include <iostream>
using namespace std;

admin::admin() {
    adminID = "";
    adminName = "";
    adminHp = "";
    adminPassword   = "";

}
admin::admin(std::string adminID, std::string adminName, std::string adminHp, std::string adminPassword) {
    this->adminID = adminID;
    this->adminName = adminName;
    this->adminHp = adminHp;
    this->adminPassword = adminPassword;
}

bool admin::login() {
    try {
        DBConnection db;
        db.prepareStatement("SELECT * FROM admin WHERE adminID=? AND adminPassword=?");
        db.stmt->setString(1, adminID);
        db.stmt->setString(2, adminPassword);
        db.QueryResult();

        if (db.res->rowsCount() == 1) {
            if (db.res->next()) {
                adminID = db.res->getString("adminID");
                adminName = db.res->getString("adminName");
                adminHp = db.res->getString("adminHp");
                adminPassword = db.res->getString("adminPassword");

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

void admin::insert() {
    DBConnection db;

    db.prepareStatement("INSERT INTO admin (adminID, adminName, adminHp, adminPassword) VALUES (?, ?, ?, ?)");

    db.stmt->setString(1, adminID);
    db.stmt->setString(2, adminName);
    db.stmt->setString(3, adminHp);
    db.stmt->setString(4, adminPassword);

    db.QueryStatement();
}
void admin::updateID() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE admin SET adminID=? WHERE adminID=?");
        db.stmt->setString(1, adminID);
        db.stmt->setString(2, adminID);

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}

void admin::updateHp() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE admin SET adminHp=? WHERE adminID=?");
        db.stmt->setString(1, adminHp);
        db.stmt->setString(2, adminID);

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}
void admin::updatePw() {
    try {
        DBConnection db;
        db.prepareStatement("UPDATE admin SET adminPassword=? WHERE adminID=?");
        db.stmt->setString(1, adminPassword);
        db.stmt->setString(2, adminID);

        db.QueryStatement();
    }
    catch (const std::exception& e) {
        cerr << "Update error: " << e.what() << endl;
    }
}
admin::~admin() {

}
