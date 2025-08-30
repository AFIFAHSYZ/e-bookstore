#pragma once
#ifndef ADMIN_H
#define ADMIN_H
#include <string>
class admin
{
public://access specifier
	std::string adminID, adminHp;
	std::string adminName, adminPassword;
	admin();//constructor mtd
	admin(std::string adminID, std::string adminName, std::string adminHp, std::string adminPassword);
	bool login();
	void insert();
	void updateID();
	void updateHp();
	void updatePw();

	~admin();//destructor mtd
};

#endif //ADMIN_H
 