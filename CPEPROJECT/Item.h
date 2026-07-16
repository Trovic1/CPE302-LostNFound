#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <vector>

enum ItemStatus {
    LOST,
    FOUND
};

struct Item {
    int id;
    ItemStatus status;
    std::string category;
    std::string description;
    std::vector<std::string> keywords;
    std::string studentName;
    std::string location;
    std::string date;
    std::string contact;

    Item(int i, ItemStatus s, std::string c, std::string d, std::vector<std::string> kw,
         std::string name, std::string loc, std::string dt, std::string cont)
        : id(i), status(s), category(c), description(d), keywords(kw),
          studentName(name), location(loc), date(dt), contact(cont) {}
};

#endif
