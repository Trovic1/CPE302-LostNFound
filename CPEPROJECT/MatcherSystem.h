#ifndef MATCHER_SYSTEM_H
#define MATCHER_SYSTEM_H

#include "Item.h"
#include <vector>
#include <string>
#include <mutex>

class MatcherSystem {
private:
    std::mutex mtx;
    std::vector<Item> lostItems;
    std::vector<Item> foundItems;
    int nextId;
    std::vector<std::string> splitKeywords(const std::string& input);
    std::string escapeJsonString(const std::string& input);
    std::string toLower(const std::string& input);
    int calculateMatchScore(const Item& lost, const Item& found);

public:
    MatcherSystem();
    
    void addLostItem(const std::string& category, const std::string& description,
                     const std::string& keywordsInput, const std::string& studentName,
                     const std::string& location, const std::string& date, const std::string& contact);
    
    void addFoundItem(const std::string& category, const std::string& description,
                      const std::string& keywordsInput, const std::string& studentName,
                      const std::string& location, const std::string& date, const std::string& contact);
    
    bool editItem(int id, const std::string& category, const std::string& description,
                  const std::string& keywordsInput, const std::string& studentName,
                  const std::string& location, const std::string& date, const std::string& contact);
    bool deleteItem(int id);
    
    void printAllItems();
    void printMatches();
    
    std::string getItemsJson();
    std::string getMatchesJson();
};

#endif
