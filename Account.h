//this is for customer account
#pragma once
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

class Account
{
public://access specifier
	std::string custID, custHp; //numerical attributes
	std::string custName, custAddress, custPassword, custEmail; // text attributes
	double custBalance;

	Account(); // constructor method
	Account(std::string custID, std::string custName, std::string custAddress, std::string custHp, std::string custPassword, std::string custEmail, double custBalance);

	bool login();
	void insert();
	void remove();
	void viewBooks();
	void addBalance(double amount);
	double getBalance() const;
	double getBookPrice(const std::string& ISBN);
	int getBookQuantity(const std::string& ISBN);
	void updateQtty(const std::string& ISBN, int quantity);
	void updateName();
	void updateEmail();
	void updateAddress();
	void updateHp();
	void updatePw();
	void getCustID(const std::string& ISBN);
	void orderBook(const std::string& custID, const std::string& ISBN, int quantity, double bookPrice);
	void viewOrder(const std::string& custID);
	void viewCart(const std::string& custID);
	void orderCartBook(const std::string& custID);
	void buyAll(const std::string& custID);
	void deductBalance(const std::string& custID, double amount);
	

	~Account(); //destructor method

};

#endif
