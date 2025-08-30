
#include <iostream>  
#include <conio.h>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <thread>
#include "Account.h" 
#include "admin.h"
#include "staff.h"
#include "Menu.h"
#include "DBConnection.h"
#include "book.h"
#include "carts.h"

using namespace std;

void registerAccount();
void regAdmin();
void regStaff();
void loginCust();
void loginAdmin();
void loginStaff();

void clearInput() {
	cin.clear(); 
	cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
}

int main() {

	int identity;
	while (true) {
		int choice;
		system("cls");
		cout << "Main Menu\n";
		cout << "1. Register\n";
		cout << "2. Login\n";
		cout << "3. Exit\n";
		cout << "Enter your choice: ";
		cin >> choice;

		if (cin.fail()) {
			clearInput();
			cout << "Invalid input. Please enter a number.\n";
			continue;
		}

		switch (choice) {
		case 1:
			system("cls");
			cout << "Choose user identity\n";
			cout << "1. Customer\n";
			cout << "2. Admin\n";
			cout << "3. Staff\n";
			cout << "4. Back to Main Menu\n";
			cout << "Enter your choice: ";
			cin >> identity;

			switch (identity) {
			case 1:
				system("cls");
				registerAccount();
				break;
			case 2:
				system("cls");
				regAdmin();
				break;
			case 3:
				system("cls");
				regStaff();
				break;
			case 4:
				break;
			default:
				cout << "Invalid choice.\nPress any key to return to main maenu.\n";
				clearInput();
				cin.get();  // Wait for user input
				break;
			}
			break;

		case 2:
			system("cls");
			cout << "Choose user identity\n";
			cout << "1. Customer\n";
			cout << "2. Admin\n";
			cout << "3. Staff\n";
			cout << "4. Back to Main Menu\n";
			cout << "Enter your choice: ";
			cin >> identity;

			switch (identity) {
			case 1:
				system("cls");
				loginCust();
				_getch();
				break;
			case 2:
				system("cls");
				loginAdmin();
				_getch();
				break;
			case 3:
				system("cls");
				loginStaff();
				_getch();
				break;
			case 4:
				break;
			default:
				cout << "Invalid choice.\nPress enter to return to main menu.";
				clearInput();

				cin.get();  // Wait for user input
				break;
			}
			break;

		case 3:
			cout << "Thank you for visiting. Please come again!.";
			exit(0);

		default:
			cout << "Invalid choice\n";
			break;
		}
	}

	return 0;
}

void logout() {
	cout << "Logging out..." << endl;
	this_thread::sleep_for(std::chrono::seconds(3)); // Wait for 3 seconds
	cout << "You have been logged out. Exiting program." << endl;
	exit(0); // Exit the program
}

void registerAccount() {
	string custID, custName, custAddress, custEmail, custPassword, custHp;
	double custBalance = 0.0; 
	cout << "REGISTER CUSTOMER PAGE\n";
	cout << "Enter customer ID: ";
	cin >> custID;
	cin.ignore();

	cout << "Enter customer name: ";
	getline(cin, custName);

	cout << "Enter customer address: ";
	getline(cin, custAddress);

	cout << "Enter customer email: ";
	cin >> custEmail;

	cout << "Enter customer password: ";
	cin >> custPassword;

	cout << "Enter customer phone number: ";
	cin >> custHp;

	cout << "Attempting to register customer account..." << endl;

	Account newAccount(custID, custName, custAddress, custPassword, custEmail, custHp, custBalance);

	try {
		newAccount.insert();
		cout << "Account registered successfully!" << endl;
	}
	catch (const exception& e) {
		cerr << "Failed to register account: " << e.what() << endl;
	}
}

void regAdmin() {
	string adminID;
	string adminName, adminHp, adminPassword;
	cout << "REGISTER ADMIN PAGE\n";
	cout << "Enter admin ID: ";
	cin >> adminID;
	cin.ignore(); // Clear newline character from input buffer

	cout << "Enter admin full name: ";
	getline(cin, adminName);

	cout << "Enter admin password: ";
	cin >> adminPassword;

	cout << "Enter admin phone number: ";
	cin >> adminHp;


	admin newAdmin(adminID, adminName, adminHp, adminPassword);
	newAdmin.insert();
	cout << "Account registered successfully!" << endl;

}

void regStaff() {
	string staffID, staffName, staffHp, staffPassword, manID;
	cout << "REGISTER STAFF PAGE\n";
	cout << "Enter staff ID: ";
	cin >> staffID;
	cout << "Enter staff name: ";
	cin >> staffName;
	cout << "Enter staff phone number: ";
	cin >> staffHp;
	cout << "Enter staff password: ";
	cin >> staffPassword;
	cout << "Enter admin ID: ";
	cin >> manID;

	// Create a staff object with provided details
	staff newStaff(staffID, staffName, staffHp,  staffPassword, manID);

	// Insert the staff details into the database
	newStaff.insert();
	cout << "Account registered successfully!" << endl;

}

//cust section
void confirmPayment(double amount) {
	cout << "Payment of RM" << amount << " confirmed." << endl;
}

void processPayment(Account& user, double amount) {
	string cardNumber, cardHolderName, expiryDate, cvv;
	int choice;

	cout << "1. Credit Card/ Debit Card\n2. Deduct from balance\nChoice: " << endl;
	cin >> choice;

	if (choice == 1) {
		cout << "Enter card number: ";
		cin >> cardNumber;
		cout << "Enter card holder name: ";
		cin.ignore(); // To ignore any leftover newline character in the buffer
		getline(cin, cardHolderName);
		cout << "Enter expiry date (MM/YY): ";
		cin >> expiryDate;
		cout << "Enter CVV: ";
		cin >> cvv;

		// Here you can add the logic to process the card payment
		cout << "Processing card payment..." << endl;
		confirmPayment(amount);
	}
	else if (choice == 2) {
		Account deduct;
		deduct.deductBalance(user.custID, amount);
		cout << "Deducting from balance..." << endl;
		confirmPayment(amount);
	}
	else {
		cout << "Invalid choice." << endl;
	}
}

void updateCust(Account& user) {
	Menu update;
	update.header = "UPDATING PROFILE FOR " + user.custID;
	update.addOption("Enter new name: ");
	update.addOption("Enter new email: ");
	update.addOption("Enter new address: ");
	update.addOption("Enter new phone: ");
	update.addOption("Change Password");

	update.addOption("Return");

	while (true) {
		int updateChoice = update.prompt();
		switch (updateChoice) {
		case 1:
			cout << "Enter new name: ";
			cin >> user.custName;
			user.updateName();
			cout << "Customer name updated successfully!" << endl;
			_getch();
			break;
		case 2:
			cout << "Enter new Email address: ";
			cin >> user.custEmail;
			user.updateEmail();
			cout << "Customer's address updated successfully!" << endl;
			_getch();
			break;
		case 3:
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear the input buffer
			cout << "Enter new address: ";
			getline(cin, user.custAddress);
			user.updateAddress();
			cout << "Customer's address updated successfully!" << endl;
			_getch();
		break;
		case 4:
			cout << "Enter customer new phone number: ";
			cin >> user.custHp;
			user.updateHp();
			cout << "Phone number updated successfully!" << endl;
			_getch();
			break;
		case 5:
			cout << "Change password: ";
			cin >> user.custPassword;
			user.updatePw();
			cout << "Password changed successfully!" << endl;
			_getch();
			break;
		case 6:
			cout << "Returning to main menu" << endl;
			return;
		default:
			cerr << "Invalid option. Please try again." << endl;
			break;
		}
	}
}

void addBalance(Account& user) {
	double amount;
	cout << "Enter amount to add to balance: ";
	cin >> amount;
	user.addBalance(amount);
	cout << "Balance updated successfully. New balance: RM" << user.getBalance() << endl;
}

void viewBookPage(Account& user) {
	try {
		user.viewBooks();
		cout << "\n1. Add to cart";
		cout << "\n2. Buy books\nChoice: ";

		int choice;
		cin >> choice;

		if (choice == 1 || choice == 2) { // Add to cart or Buy book
			string ISBN;
			int quantity;
			cout << "Enter ISBN of the book: ";
			cin >> ISBN;
			cout << "Enter quantity: ";
			cin >> quantity;

			double bookPrice = user.getBookPrice(ISBN);
			int availableQuantity = user.getBookQuantity(ISBN);

			if (availableQuantity >= quantity) {
				if (choice == 1) {
					Carts cart;
					double totalcart = quantity * bookPrice;
					cart.setCustID(user.custID);
					cart.setISBN(ISBN);
					cart.setQtty(quantity);
					cart.setBookPrice(bookPrice);
					cart.setTotalcart(totalcart);
					cart.insert();
				}
				else if (choice == 2) { // Buy book
					user.orderBook(user.custID, ISBN, quantity, bookPrice);

					book book(ISBN);
					book.updateQtty(quantity); 
					processPayment(user, bookPrice * quantity);
					cout << "Book bought successfully!" << endl;
				}
			}
			else {
				cout << "Book in stock is not enough. Please reduce the quantity." << endl;
			}
		}
		_getch();
	}
	catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << std::endl;
	}

}

void viewOrder(Account& user) {
		try {
			Account viewHis;
			viewHis.viewOrder(user.custID);
		}
		catch (const std::exception& e) {
			std::cerr << "Error: " << e.what() << std::endl;
		}

	}

void viewCart(Account& user) {
	try {
		Account viewCart;
		viewCart.viewCart(user.custID);
	}
	catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << std::endl;
	}

}

void home(Account& user) {
	Menu homeMenu;
	homeMenu.header = "Welcome, " + user.custName;
	homeMenu.addOption("View Profile");
	homeMenu.addOption("Edit Profile");
	homeMenu.addOption("Add Balance");
	homeMenu.addOption("View Book");
	homeMenu.addOption("View Order");
	homeMenu.addOption("View Cart");
	homeMenu.addOption("Logout");

	while (true) {
		switch (homeMenu.prompt()) {
		case 1: // View Profile
			cout << "Profile Information:" << endl;
			cout << "ID: " << user.custID << endl;
			cout << "Name: " << user.custName << endl;
			cout << "Email: " << user.custEmail << endl;
			cout << "Address: " << user.custAddress << endl;
			cout << "Phone: " << user.custHp << endl;
			cout << "Balance: RM" << user.custBalance << endl;
			cout << "PRESS ANY KEY TO CONTINUE" << endl;
			_getch();
			break;
		case 2: 
			updateCust(user);
			_getch();
			break;

		case 3: 
			addBalance(user);
			_getch(); 
			break;

		case 4: 
			viewBookPage(user);
			_getch();
			break;		
		case 5: 
			viewOrder(user);
			_getch();
			break;
		case 6: 
			viewCart(user); 
			cout << "\n1. Buy all book"<< endl; 
			cout << "2.Buy selected book" << endl;
			cout << "3.Update new quantity"<< endl;
			cout << "4.Remove book" << endl;
			cout << "5.Return\nChoice: ";
			int choice;
			cin >> choice;
			switch (choice) {
			case 1: {
				Account buy;
				buy.buyAll(user.custID);
				break;
			}
			case 2: {
				Account buy;
				buy.orderCartBook(user.custID);
				break;
			}
			case 3: {
				string ISBN;
				cout << "Enter ISBN of the book to update quantity: ";
				cin >> ISBN;
				Carts update;
				update.updateQtty(ISBN);
				break;
			}
			case 4: {
				string ISBN;
				cout << "Enter ISBN of the book to remove: ";
				cin >> ISBN;
				Carts remove;
				remove.remove(ISBN);
				break;
			}
			case 5 :
				break;
			default:
				cout << "Invalid choice" << endl;
			}
			_getch();
			break;
		case 7: 
			logout();
		default:
			break;
		}
	}
}

//admin(std::string adminID, std::string adminName, std::string adminHp, std::string adminPassword);
void updateAdminInformation(admin& user) {
	system("cls");
	Menu update;
	update.header = "UPDATING INFORMATION FOR " + user.adminID;
	update.addOption("UPDATE PHONE NUMBER");
	update.addOption("CHANGE PASSWORD");
	update.addOption("Return");

	while (true) {
		int updateChoice = update.prompt();
		switch (updateChoice) {
		case 1:
			cout << "Enter Admin new phone number: ";
			cin >> user.adminHp;
			user.updateHp();
			cout << "Phone number updated successfully!" << endl;
			_getch();
			break;
		case 2:
			cout << "Change password: ";
			cin >> user.adminPassword;
			user.updatePw();
			cout << "Password changed successfully!" << endl;
			_getch();
			break;
		case 3:
			cout << "Returning to main menu" << endl;
			return;
		default:
			cerr << "Invalid option. Please try again." << endl;
			break;
		}
	}
}

void addNewEmployee() {
	string staffID, staffName, staffHp, staffPassword, adminID;

	cout << "Enter new staff ID: ";
	cin >> staffID;
	cin.ignore();
	cout << "Enter staff full name: ";
	getline(cin, staffName);
	cout << "Enter staff password: ";
	cin >> staffPassword;
	cout << "Enter staff phone number: ";
	cin >> staffHp;
	cout << "Enter Admin ID: ";
	cin >> adminID;

	try {
		staff newStaff(staffID, staffName, staffHp, staffPassword, adminID);
		newStaff.insert();
		cout << "Account registered successfully!" << endl;
	}
	catch (const std::exception& e) {
		cerr << "Error: " << e.what() << endl;
	}
	_getch();
}

void deleteEmployee() {
	string staffID;
	cout << "Enter the staff ID of the employee to delete: ";
	cin >> staffID;

	try {
		staff delStaff(staffID, "", "", "", "");
		delStaff.remove();
	}
	catch (const exception& e) {
		cerr << "Error: " << e.what() << endl;
	}
	_getch();
}

void home(admin& user) {
	Menu AdminMenu;
	AdminMenu.header = "Welcome, " + user.adminName + " " + user.adminID + "!";
	AdminMenu.addOption("View Profile");
	AdminMenu.addOption("Update Admin Information");
	AdminMenu.addOption("Add New Employee");
	AdminMenu.addOption("Delete Employee");
	AdminMenu.addOption("Logout");

	while (true) {
		switch (AdminMenu.prompt()) {
		case 1:
			system("cls");
			cout << "Profile Information:" << endl;
			cout << "ID: " << user.adminID << endl;
			cout << "Name: " << user.adminName << endl;
			cout << "Phone: " << user.adminHp << endl;
			cout << "Password: " << user.adminPassword << endl;
			cout << "PRESS ANY KEY TO CONTINUE" << endl;

			_getch();
			break;
		case 2:
			updateAdminInformation(user);
			break;
		case 3:
			addNewEmployee();
			break;
		case 4:
			deleteEmployee();
			break;
		case 5:
			logout();
		default:
			cout << "Invalid option. Please try again." << endl;
			break;
		}
	}
}

//staff section
void addBooks() {
	Menu addMenu;
	addMenu.header = "ADD BOOK";
	addMenu.addOption("Book ISBN: ");
	addMenu.addOption("Book Name: ");
	addMenu.addOption("Book Author: ");
	addMenu.addOption("Book Description: ");
	addMenu.addOption("Book Quantity: ");
	addMenu.addOption("Date Published: ");
	addMenu.addOption("Retail Price");
	addMenu.addOption("Add");
	addMenu.addOption("Back");

	string ISBN, bookName, bookAuthor, bookDesc;
	int bookQuantity;
	tm datePublish = {};
	double bookPrice;

	while (1) {
		int choice = addMenu.prompt();
		switch (choice) {
		case 1:
			cout << "\nEnter ISBN: ";
			cin >> ISBN;
			addMenu.setValue(0, ISBN);
			break;
		case 2:
			cout << "\nEnter book's name: ";
			cin >> bookName;
			addMenu.setValue(1, bookName);
			break;
		case 3:
			cout << "\nEnter author's name: ";
			cin >> bookAuthor;
			addMenu.setValue(2, bookAuthor);
			break;
		case 4:
			cout << "\nEnter book's description: ";
			cin >> bookDesc;
			addMenu.setValue(3, bookDesc);
			break;
		case 5:
			cout << "\nEnter book's quantity: ";
			cin >> bookQuantity;
			addMenu.setValue(4, to_string(bookQuantity));
			break;
		case 6:
			cout << "\nEnter date published (YYYY MM DD): ";
			cin >> datePublish.tm_year >> datePublish.tm_mon >> datePublish.tm_mday;
			datePublish.tm_year -= 1900;
			datePublish.tm_mon -= 1;
			char dateStr[11];
			strftime(dateStr, 11, "%Y-%m-%d", &datePublish);
			addMenu.setValue(5, dateStr);
			break;
		case 7:
			cout << "\nEnter book's retail price: ";
			cin >> bookPrice;
			addMenu.setValue(6, to_string(bookPrice));
			break;
		case 8:
		{
			book newBook(ISBN, bookName, bookAuthor, bookDesc, bookQuantity, datePublish, bookPrice);
			newBook.insert();
			cout << "Book added successfully!" << endl;
		}
		break;
		case 9:
			return;
		default:
			cout << "Invalid option. Please try again." << endl;
			break;
		}
	}
}

void updateBook() {
	string ISBN, bookName, bookAuthor, bookDesc;
	int bookQuantity = 0;
	tm datePublish = {};
	double bookPrice = 0;

	try {
		cout << "Enter the ISBN of the book to update: ";
		cin >> ISBN;

		book updateBook(ISBN, "", "", "", 0, tm{}, 0.0);

		Menu updateMenu;
		updateMenu.header = "Updating Book Information for ISBN: " + ISBN;
		updateMenu.addOption("Update Book Name");
		updateMenu.addOption("Update Author Name");
		updateMenu.addOption("Update Description");
		updateMenu.addOption("Update Date Published");
		updateMenu.addOption("Update Quantity");
		updateMenu.addOption("Update Price");
		updateMenu.addOption("Return");

		while (true) {
			switch (updateMenu.prompt()) {
			case 1:
				cin.ignore();  // Clear the input buffer
				cout << "Enter new book name: ";
				getline(cin, bookName);
				updateBook.bookName = bookName;
				updateBook.updateName();
				cout << "Name updated successfully!" << endl;
				_getch();
			break;
			case 2:
				cout << "Enter new author name: ";
				getline(cin, bookAuthor);
				updateBook.bookAuthor = bookAuthor;
				updateBook.updateAuthor();
				cout << "Author's Name updated successfully!" << endl;
				_getch();
				break;
			case 3:
				cout << "Enter new description: ";
				getline(cin, bookDesc);
				updateBook.bookDesc = bookDesc;
				updateBook.updateDesc();
				cout << "Description updated successfully!" << endl;
				_getch();
				break;
			case 4:
				cout << "Enter new date published (YYYY MM DD): ";
				cin >> datePublish.tm_year >> datePublish.tm_mon >> datePublish.tm_mday;
				datePublish.tm_year -= 1900; // Adjust for tm struct's year offset
				datePublish.tm_mon -= 1; // Adjust for tm struct's month offset
				updateBook.datePublish = datePublish;
				updateBook.updateDate();
				cout << "Date published updated successfully!" << endl;
				_getch();
				break;
			case 5:
				cout << "Enter new quantity: ";
				cin >> bookQuantity;
				updateBook.bookQuantity = bookQuantity;
				updateBook.updateQuantity();
				cout << "Quantity updated successfully!" << endl;
				_getch();
				break;
			case 6:
				cout << "Enter new price: ";
				cin >> bookPrice;
				updateBook.bookPrice = bookPrice;
				updateBook.updatePrice();
				cout << "Retail price updated successfully!" << endl;
				_getch();
				break;
			case 7:
				cout << "Press Enter to return back." << endl;
				return;
			default:
				cout << "Invalid option. Please try again." << endl;
				break;
			}
		}
	}
	catch (const std::exception& e) {
		cerr << "Error: " << e.what() << endl;
	}
}

void delBook() {
	string ISBN;
	try {
		cout << "Enter ISBN of the book to remove: ";
		cin >> ISBN;

		book delBook(ISBN, "", "", "", 0, tm{}, 0.0);
		delBook.remove();
	}
	catch (const exception& e) {
		cerr << "Error: " << e.what() << endl;
	}

}

void viewReport() {
	Menu viewRep;
	viewRep.header = "Viewing Report";
	viewRep.addOption("Best Selling title per month");
	viewRep.addOption("Best Selling Author");
	viewRep.addOption("Total Sales by Month");
	viewRep.addOption("Return");

	staff viewReport;
	while (true) {
		switch (viewRep.prompt()) {
		case 1:
			cout << "Generating Best Selling Title Per Month Report..." << endl;
			viewReport.titleReport();
			_getch();
			break;
		case 2:
			cout << "Generating Best Selling Author Report..." << endl;
			viewReport.authorReport();
			_getch();
			break;
		case 3:
			cout << "Generating Total Sales by Month Report..." << endl;
			viewReport.saleMonthly();
			_getch();
			break;
		case 4:
			cout << "Returning to the previous menu..." << endl;
			return;
		default:
			cout << "Invalid option. Please try again." << endl;
		}
	}
}

void orderHist() {
	try {
		string custID;
		cout << "Enter customer's ID to view order history: ";
		cin >> custID;

		staff viewHis;
		viewHis.viewHist(custID);
	}
	catch (const std::exception& e) {
		std::cerr <<  "Error: " << e.what() << std::endl;
	}

}

void updateStaff(staff& user) {
	system("cls");
	Menu update;
	update.header = "UPDATING INFORMATION FOR " + user.staffID;
	update.addOption("UPDATE PHONE NUMBER");
	update.addOption("CHANGE PASSWORD");
	update.addOption("Return");


	while (true) {
		int updateChoice = update.prompt();
		switch (updateChoice) {
		case 1:
			cout << "Enter Admin new phone number: ";
			cin >> user.staffHp;
			user.updateHp();
			cout << "Phone number updated successfully!" << endl;
			_getch();
			break;
		case 2:
			cout << "Change password: ";
			cin >> user.staffPassword;
			user.updatePw();
			cout << "Password changed successfully!" << endl;
			_getch();
			break;
		case 3:
			cout << "Press enter to return back." << endl;
			return;
		default:
			cerr << "Invalid option. Please try again." << endl;
			break;
		}
	}
}

void home(staff& user) {
	Menu homeMenu;
	homeMenu.header = "Welcome, " + user.staffName + " " + user.staffID + "!";
	homeMenu.addOption("Add Books");
	homeMenu.addOption("Edit Books Information");
	homeMenu.addOption("Remove Book");
	homeMenu.addOption("Generate Report");
	homeMenu.addOption("Customer Purchase History");
	homeMenu.addOption("Update Staff Information");
	homeMenu.addOption("Logout");

	while (true) {
		switch (homeMenu.prompt()) {
		case 1:
			addBooks();
			_getch();
			break;
		case 2:
			updateBook();
			_getch();
			break;
		case 3:
			delBook();
			_getch();
			break;
		case 4:
			viewReport();
			_getch();
			break;
		case 5:
			orderHist();
			_getch();
			break;
		case 6:
			updateStaff(user);
			_getch();
			break;
		case 7:
			logout();
		default:
			cout << "Invalid option. Please try again." << endl;
			break;
		}
	}
}

void loginCust() {
	Menu loginMenu;
	loginMenu.header = "LOGIN";
	loginMenu.addOption("Username:");
	loginMenu.addOption("Password:");
	loginMenu.addOption("Login");
	loginMenu.addOption("Back");

	Account user;

	while (1) {
		switch (loginMenu.prompt()) {
		case 1:
			cout << "Insert Username: ";
			cin >> user.custID;
			loginMenu.setValue(0, user.custID);
			break;
		case 2:
			cout << "Insert Password: ";
			cin >> user.custPassword;
			loginMenu.setValue(1, user.custPassword);
			break;
		case 3:
			if (user.login()) {
				home(user); 
				return; // Exit
			}
			else {
				cout << "Invalid Login" << endl;
				_getch();
			}
			break;
		case 4:
			break;
		default:
			cout << "Invalid choice.\nPress enter to return to main menu.";
			clearInput();
			cin.get();  // Wait for user input
			break;
		}
	}
}

void loginAdmin() {
	Menu loginMenu;
	loginMenu.header = "LOGIN";
	loginMenu.addOption("Username:");
	loginMenu.addOption("Password:");
	loginMenu.addOption("Login");
	loginMenu.addOption("Back");

	admin user;

	while (true) {
		switch (loginMenu.prompt()) {
		case 1:
			cout << "Insert ID: ";
			cin >> user.adminID;
			loginMenu.setValue(0, user.adminID);
			break;
		case 2:
			cout << "Insert Password: ";
			cin >> user.adminPassword;
			loginMenu.setValue(1, user.adminPassword);
			break;
		case 3:
			if (user.login()) {
				home(user); // Move to admin home menu after successful login
				return;
			}
			else {
				cout << "Invalid Login" << endl;
				_getch(); // Wait for a key press
			}
			break;
		case 4:
			return;
		default:
			cout << "Invalid choice.\nPress enter to return to main menu.";
			clearInput();
			cin.get();  // Wait for user input
			break;
		}
	}
}

void loginStaff() {
	Menu loginMenu;
	loginMenu.header = "LOGIN";
	loginMenu.addOption("Username:");
	loginMenu.addOption("Password:");
	loginMenu.addOption("Login");
	loginMenu.addOption("Back");

	staff user;

	while (1) {
		switch (loginMenu.prompt()) {
		case 1:
			cout << "Insert ID: ";
			cin >> user.staffID;
			loginMenu.setValue(0, user.staffID);
			break;
		case 2:
			cout << "Insert Password: ";
			cin >> user.staffPassword;
			loginMenu.setValue(1, user.staffPassword);
			break;
		case 3:
			if (user.login()) {
				home(user); // Move after successful login
				return;
			}
			else {
				cout << "Invalid Login" << endl;
				_getch(); // Wait for a key press
			}
			break;
		case 4:
			break;
		default:
			cout << "Invalid choice.\nPress enter to return to main menu.";
			clearInput();
			cin.get();  // Wait for user input
			break;
		}
	}
}
