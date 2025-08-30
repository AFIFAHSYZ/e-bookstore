#include "Menu.h"
#include <iostream>
#include <conio.h> // For _getch()
#include <cstdlib> // For system("cls")
using namespace std;

Menu::Menu() {
    header = "";
    footer = "Select option:";
    bullet = "-";
}

int Menu::prompt() {
    int selected = -1;
    do {
        system("cls"); // clear screen
        cout << header << endl;
        for (int i = 0; i < options.size(); i++) { // loop through each option
            cout << i + 1 << bullet << options[i].first;
            if (options[i].second != "") {
                cout << " : " << options[i].second;
            }
            cout << endl;
        }
        cout << footer << endl;

        char input = _getch();
        selected = input - '0'; // Convert char to int
    } while (selected < 1 || selected > options.size());
    return selected;
}

void Menu::addOption(const std::string& option) {
    options.push_back({ option, "" });
}

void Menu::setValue(int index, const std::string& value) {
    if (index >= 0 && index < options.size()) {
        options[index].second = value;
    }
}

Menu::~Menu() {
    options.clear();
}
