#include "MatcherSystem.h"
#include <iostream>
#include <sstream>
#include <algorithm>

MatcherSystem::MatcherSystem() : nextId(1) {}

std::string MatcherSystem::toLower(const std::string& input) {
    std::string result = input;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

std::vector<std::string> MatcherSystem::splitKeywords(const std::string& input) {
    std::vector<std::string> keywords;
    std::stringstream ss(input);
    std::string word;
    while (std::getline(ss, word, ',')) {
        size_t start = word.find_first_not_of(" \t");
        size_t end = word.find_last_not_of(" \t");
        if (start != std::string::npos && end != std::string::npos) {
            std::string kw = word.substr(start, end - start + 1);
            kw = toLower(kw);
            keywords.push_back(kw);
        }
    }
    return keywords;
}

int MatcherSystem::calculateMatchScore(const Item& lost, const Item& found) {
    int score = 0;

    // 1. Category match (30 points)
    if (toLower(lost.category) == toLower(found.category)) {
        score += 30;
    } else {
        return 0; // Category MUST match for any result
    }

    // 2. Exact keyword matches (20 points each)
    for (size_t i = 0; i < lost.keywords.size(); ++i) {
        for (size_t j = 0; j < found.keywords.size(); ++j) {
            if (lost.keywords[i] == found.keywords[j]) score += 20;
        }
    }

    // 3. Partial keyword matches - check if one keyword contains another (10 points each)
    for (size_t i = 0; i < lost.keywords.size(); ++i) {
        for (size_t j = 0; j < found.keywords.size(); ++j) {
            if (lost.keywords[i] != found.keywords[j]) { // Skip already counted exact matches
                if (lost.keywords[i].find(found.keywords[j]) != std::string::npos || found.keywords[j].find(lost.keywords[i]) != std::string::npos) {
                    score += 10;
                }
            }
        }
    }

    // 4. Description word overlap (5 points per shared word)
    std::vector<std::string> lostWords, foundWords;
    std::stringstream lss(toLower(lost.description)), fss(toLower(found.description));
    std::string w;
    while (lss >> w) if (w.size() > 2) lostWords.push_back(w);
    while (fss >> w) if (w.size() > 2) foundWords.push_back(w);
    for (size_t i = 0; i < lostWords.size(); ++i) {
        for (size_t j = 0; j < foundWords.size(); ++j) {
            if (lostWords[i] == foundWords[j]) score += 5;
        }
    }

    // 5. Location match (10 points)
    if (!lost.location.empty() && !found.location.empty()) {
        if (toLower(lost.location) == toLower(found.location)) {
            score += 10;
        }
    }

    return score;
}

void MatcherSystem::addLostItem(const std::string& category, const std::string& description,
                                 const std::string& keywordsInput, const std::string& studentName,
                                 const std::string& location, const std::string& date, const std::string& contact) {
    std::lock_guard<std::mutex> lock(mtx);
    std::string cat = toLower(category);
    Item newItem(nextId++, LOST, cat, description, splitKeywords(keywordsInput), studentName, location, date, contact);
    lostItems.push_back(newItem);
}

void MatcherSystem::addFoundItem(const std::string& category, const std::string& description,
                                  const std::string& keywordsInput, const std::string& studentName,
                                  const std::string& location, const std::string& date, const std::string& contact) {
    std::lock_guard<std::mutex> lock(mtx);
    std::string cat = toLower(category);
    Item newItem(nextId++, FOUND, cat, description, splitKeywords(keywordsInput), studentName, location, date, contact);
    foundItems.push_back(newItem);
}

bool MatcherSystem::editItem(int id, const std::string& category, const std::string& description,
                              const std::string& keywordsInput, const std::string& studentName,
                              const std::string& location, const std::string& date, const std::string& contact) {
    std::lock_guard<std::mutex> lock(mtx);
    std::string cat = toLower(category);
    std::vector<std::string> kw = splitKeywords(keywordsInput);

    for (size_t i = 0; i < lostItems.size(); ++i) {
        if (lostItems[i].id == id) { 
            lostItems[i].category = cat;
            lostItems[i].description = description;
            lostItems[i].keywords = kw;
            lostItems[i].studentName = studentName;
            lostItems[i].location = location;
            lostItems[i].date = date;
            lostItems[i].contact = contact;
            return true; 
        }
    }
    for (size_t i = 0; i < foundItems.size(); ++i) {
        if (foundItems[i].id == id) { 
            foundItems[i].category = cat;
            foundItems[i].description = description;
            foundItems[i].keywords = kw;
            foundItems[i].studentName = studentName;
            foundItems[i].location = location;
            foundItems[i].date = date;
            foundItems[i].contact = contact;
            return true; 
        }
    }
    return false;
}

bool MatcherSystem::deleteItem(int id) {
    std::lock_guard<std::mutex> lock(mtx);
    for (std::vector<Item>::iterator it = lostItems.begin(); it != lostItems.end(); ++it) {
        if (it->id == id) {
            lostItems.erase(it);
            return true;
        }
    }
    for (std::vector<Item>::iterator it = foundItems.begin(); it != foundItems.end(); ++it) {
        if (it->id == id) {
            foundItems.erase(it);
            return true;
        }
    }
    return false;
}

void MatcherSystem::printAllItems() {
    std::lock_guard<std::mutex> lock(mtx);
    std::cout << "\n--- Lost Items ---\n";
    for (size_t i = 0; i < lostItems.size(); ++i) {
        std::cout << "ID: " << lostItems[i].id << " | Category: " << lostItems[i].category 
                  << " | Description: " << lostItems[i].description << "\n";
    }
    std::cout << "\n--- Found Items ---\n";
    for (size_t i = 0; i < foundItems.size(); ++i) {
        std::cout << "ID: " << foundItems[i].id << " | Category: " << foundItems[i].category 
                  << " | Description: " << foundItems[i].description << "\n";
    }
}

void MatcherSystem::printMatches() {
    std::lock_guard<std::mutex> lock(mtx);
    std::cout << "\n--- Matches ---\n";
    bool anyMatch = false;
    for (size_t i = 0; i < lostItems.size(); ++i) {
        for (size_t j = 0; j < foundItems.size(); ++j) {
            int score = calculateMatchScore(lostItems[i], foundItems[j]);
            if (score > 0) {
                anyMatch = true;
                std::string confidence = "Low";
                if (score >= 60) confidence = "High";
                else if (score >= 40) confidence = "Medium";
                
                std::cout << "Match Found! Confidence: " << confidence << " (Score: " << score << ")\n"
                          << "  Lost ID: " << lostItems[i].id << " (" << lostItems[i].description << ")\n"
                          << "  Found ID: " << foundItems[j].id << " (" << foundItems[j].description << ")\n"
                          << "  Contact to return: " << foundItems[j].contact << "\n\n";
            }
        }
    }
    if (!anyMatch) {
        std::cout << "No matches found at this time.\n";
    }
}

std::string MatcherSystem::escapeJsonString(const std::string& input) {
    std::string output;
    for (size_t i = 0; i < input.size(); ++i) {
        char c = input[i];
        if (c == '"') output += "\\\"";
        else if (c == '\\') output += "\\\\";
        else if (c == '\n') output += "\\n";
        else if (c == '\r') continue;
        else output += c;
    }
    return output;
}

std::string MatcherSystem::getItemsJson() {
    std::lock_guard<std::mutex> lock(mtx);
    std::stringstream ss;
    ss << "[";
    bool first = true;
    for (size_t i = 0; i < lostItems.size(); ++i) {
        if (!first) ss << ",";
        first = false;
        ss << "{";
        ss << "\"id\":" << lostItems[i].id << ",";
        ss << "\"status\":\"Lost\",";
        ss << "\"category\":\"" << escapeJsonString(lostItems[i].category) << "\",";
        ss << "\"description\":\"" << escapeJsonString(lostItems[i].description) << "\",";
        ss << "\"studentName\":\"" << escapeJsonString(lostItems[i].studentName) << "\",";
        ss << "\"location\":\"" << escapeJsonString(lostItems[i].location) << "\",";
        ss << "\"date\":\"" << escapeJsonString(lostItems[i].date) << "\",";
        ss << "\"contact\":\"" << escapeJsonString(lostItems[i].contact) << "\",";
        ss << "\"keywords\":[";
        for (size_t j = 0; j < lostItems[i].keywords.size(); ++j) {
            if (j > 0) ss << ",";
            ss << "\"" << escapeJsonString(lostItems[i].keywords[j]) << "\"";
        }
        ss << "]}";
    }
    for (size_t i = 0; i < foundItems.size(); ++i) {
        if (!first) ss << ",";
        first = false;
        ss << "{";
        ss << "\"id\":" << foundItems[i].id << ",";
        ss << "\"status\":\"Found\",";
        ss << "\"category\":\"" << escapeJsonString(foundItems[i].category) << "\",";
        ss << "\"description\":\"" << escapeJsonString(foundItems[i].description) << "\",";
        ss << "\"studentName\":\"" << escapeJsonString(foundItems[i].studentName) << "\",";
        ss << "\"location\":\"" << escapeJsonString(foundItems[i].location) << "\",";
        ss << "\"date\":\"" << escapeJsonString(foundItems[i].date) << "\",";
        ss << "\"contact\":\"" << escapeJsonString(foundItems[i].contact) << "\",";
        ss << "\"keywords\":[";
        for (size_t j = 0; j < foundItems[i].keywords.size(); ++j) {
            if (j > 0) ss << ",";
            ss << "\"" << escapeJsonString(foundItems[i].keywords[j]) << "\"";
        }
        ss << "]}";
    }
    ss << "]";
    return ss.str();
}

std::string MatcherSystem::getMatchesJson() {
    std::lock_guard<std::mutex> lock(mtx);
    std::stringstream ss;
    ss << "[";
    bool first = true;
    for (size_t i = 0; i < lostItems.size(); ++i) {
        for (size_t j = 0; j < foundItems.size(); ++j) {
            int score = calculateMatchScore(lostItems[i], foundItems[j]);
            if (score > 0) {
                if (!first) ss << ",";
                first = false;
                
                std::string confidence;
                if (score >= 60) confidence = "High";
                else if (score >= 40) confidence = "Medium";
                else confidence = "Low";

                ss << "{";
                ss << "\"lostId\":" << lostItems[i].id << ",";
                ss << "\"foundId\":" << foundItems[j].id << ",";
                ss << "\"lostDesc\":\"" << escapeJsonString(lostItems[i].description) << "\",";
                ss << "\"foundDesc\":\"" << escapeJsonString(foundItems[j].description) << "\",";
                ss << "\"lostStudent\":\"" << escapeJsonString(lostItems[i].studentName) << "\",";
                ss << "\"foundStudent\":\"" << escapeJsonString(foundItems[j].studentName) << "\",";
                ss << "\"lostContact\":\"" << escapeJsonString(lostItems[i].contact) << "\",";
                ss << "\"foundContact\":\"" << escapeJsonString(foundItems[j].contact) << "\",";
                ss << "\"score\":" << score << ",";
                ss << "\"confidence\":\"" << confidence << "\"";
                ss << "}";
            }
        }
    }
    ss << "]";
    return ss.str();
}
