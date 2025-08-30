#pragma once
#ifndef STAFF_H
#define STAFF_H
#include <string>
class staff
{
public://access specifier
	std::string staffID, staffHp, manID;
	std::string staffName, staffPassword;
	staff();//constructor mtd
	staff(std::string staffID, std::string staffName, std::string staffHp , std::string staffPassword, std::string manID);
	bool login();
	void insert();
	void updateHp();
	void updatePw();
	void remove();
	void titleReport();
	void authorReport();
	void saleMonthly();
	void viewHist(const std::string& custID);
	~staff();//destructor mtd
};

#endif //staff_h
