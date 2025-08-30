#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

class Menu {
public:
    Menu();
    ~Menu();

    void addOption(const std::string& option);
    void setValue(int index, const std::string& value);
    int prompt();

    std::string header;
    std::string footer;
    std::string bullet;

private:
    std::vector<std::pair<std::string, std::string>> options; // Store option text and value
};

#endif // MENU_H
