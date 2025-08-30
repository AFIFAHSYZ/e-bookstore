#pragma once
#ifndef CARTS_H
#define CARTS_H

#include <iostream>
#include <string>

class Carts {
public:
    std::string ISBN, custID;
    int cartID, qtty;
    double bookPrice, totalcart;

    // Constructors
    Carts();
    Carts(int cartID, std::string custID, std::string ISBN, double bookPrice, int qtty, double totalcart);

    // Member functions
    void insert();
    void updateQtty(std::string ISBN);
    void remove(std::string ISBN);
    void setCustID(const std::string& custID);
    void setISBN(const std::string& ISBN);
    void setBookPrice(double bookPrice);
    void setQtty(int qtty);
    void setTotalcart(double totalcart);
 //   double getTotalAmountFromCart(const string& custID);
    // Destructor
    ~Carts();
};

#endif // CARTS_H
