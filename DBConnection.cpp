//DBConnection.cpp
#include "DBConnection.h"
#include "DBConnection.h"
#include <conio.h>


using namespace std;
using namespace sql;

DBConnection::DBConnection() {
	try {
		mysql::MySQL_Driver* driver = mysql::get_mysql_driver_instance();

		cout << "Attempting to connect to the database..." << endl;
		connection = driver->connect("tcp://127.0.0.1:3306", "root", "");
		//database address, username, password

		cout << "Connected to the database successfully." << endl;

		connection->setSchema("bookstore"); //database name
		stmt = nullptr;
		res = nullptr;
	}
	catch (sql::SQLException& e) {
		cout << "Failed to connect to the database." << endl;
		cout << "Error code: " << e.getErrorCode() << endl;
		cout << "SQLState: " << e.getSQLState() << endl;
		cout << "Error message: " << e.what() << endl;
	}
}


DBConnection::~DBConnection() {
	try {
		if (connection) {
			connection->close();
		}
		if (stmt) {
			stmt->close();
		}
		if (res) {
			res->close();
		}
	}
	catch (sql::SQLException& e) {
		if (e.getErrorCode() != 0) {
			cout << "# ERR: SQLException in " << __FILE__;
			cout << "(" << __FUNCTION__ << ") on line " << __LINE__ << endl;
			cout << "# ERR: " << e.what();
			cout << " (MySQL error code: " << e.getErrorCode();
			cout << ", SQLState: " << e.getSQLState() << " )" << endl;
			_getch();
		}
	}
}

void DBConnection::prepareStatement(string query) {
	stmt = connection->prepareStatement(query);
}

void DBConnection::QueryStatement() {

	try {
		stmt->executeUpdate();
	}
	catch (sql::SQLException& e) {
		cout << "# ERR: SQLException in " << __FILE__;
		cout << "(" << __FUNCTION__ << ") on line " << __LINE__ << endl;
		cout << "# ERR: " << e.what();
		cout << " (MySQL error code: " << e.getErrorCode();
		cout << ", SQLState: " << e.getSQLState() << " )" << endl;
		_getch();
	}
}

void DBConnection::QueryResult() {

	try {
		res = stmt->executeQuery();
	}
	catch (sql::SQLException& e) {
		cout << "# ERR: SQLException in " << __FILE__;
		cout << "(" << __FUNCTION__ << ") on line " << __LINE__ << endl;
		cout << "# ERR: " << e.what();
		cout << " (MySQL error code: " << e.getErrorCode();
		cout << ", SQLState: " << e.getSQLState() << " )" << endl;
		_getch();
	}

}
