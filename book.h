#pragma once
#ifndef BOOK_H
#define BOOK_H
#include <string>
#include <ctime>
using namespace std;

class book
{
public:
	string ISBN, bookName, bookAuthor, bookDesc;
	int bookQuantity;
	tm datePublish;
	double bookPrice;
	book();
	book(string ISBN, string bookName, string bookAuthor, string bookDesc, int bookQuantity, tm datePublish, double bookPrice);
	void insert();
	void updateName();
	void updateAuthor();
	void updateDesc();
	void updateQuantity();
	void updateDate();
	void updatePrice();
	void remove();
	book(const std::string& isbn); // Constructor declaration
	bool fetchDetails();
	void updateQtty(int quantity);
	~book();

private:
	std::string formatDateToString(const std::tm& date);

};
#endif //BOOK_H

