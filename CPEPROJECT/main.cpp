#include "MatcherSystem.h"
#include "SimpleServer.h"
#include <iostream>
#include <string>
#include <thread>

void displayMenu() {
    std::cout << "\n=====================================\n";
    std::cout << "     Lost and Found System Menu      \n";
    std::cout << "=====================================\n";
    std::cout << "1. Add Lost Item\n";
    std::cout << "2. Add Found Item\n";
    std::cout << "3. View All Items\n";
    std::cout << "4. View Matches\n";
    std::cout << "5. Exit\n";
    std::cout << "=====================================\n";
    std::cout << "Enter your choice: ";
}

int main() {
    MatcherSystem system;
    
    // Start the server in the background thread
    std::thread serverThread([&]() {
        SimpleServer server(8080, "./public", &system);
        server.start();
    });
    serverThread.detach();

    std::string choiceStr;

    while (true) {
        displayMenu();
        std::getline(std::cin, choiceStr);
        int choice = 0;
        if (!choiceStr.empty()) {
            choice = choiceStr[0] - '0';
        }

        if (choice == 1 || choice == 2) {
            std::string category, description, keywords, studentName, location, date, contact;
            
            int step = 0;
            std::string input;
            
            std::cout << "\n--- Entering Item Details (type '<' to go back, 'cancel' to exit) ---\n";
            std::cout << "--- Press ENTER to keep the current value shown in brackets [...] ---\n";
            
            while (step < 7) {
                if (step == 0) {
                    std::cout << "Enter Category [" << category << "]: ";
                    std::getline(std::cin, input);
                    if (input == "cancel") { step = -1; break; }
                    if (input == "<") { std::cout << "Already at first step.\n"; continue; }
                    if (!input.empty()) category = input;
                    step++;
                } else if (step == 1) {
                    std::cout << "Enter Description [" << description << "]: ";
                    std::getline(std::cin, input);
                    if (input == "cancel") { step = -1; break; }
                    if (input == "<") { step--; continue; }
                    if (!input.empty()) description = input;
                    step++;
                } else if (step == 2) {
                    std::cout << "Enter Keywords (comma separated) [" << keywords << "]: ";
                    std::getline(std::cin, input);
                    if (input == "cancel") { step = -1; break; }
                    if (input == "<") { step--; continue; }
                    if (!input.empty()) keywords = input;
                    step++;
                } else if (step == 3) {
                    std::cout << "Enter Student Name [" << studentName << "]: ";
                    std::getline(std::cin, input);
                    if (input == "cancel") { step = -1; break; }
                    if (input == "<") { step--; continue; }
                    if (!input.empty()) studentName = input;
                    step++;
                } else if (step == 4) {
                    std::cout << "Enter Location [" << location << "]: ";
                    std::getline(std::cin, input);
                    if (input == "cancel") { step = -1; break; }
                    if (input == "<") { step--; continue; }
                    if (!input.empty()) location = input;
                    step++;
                } else if (step == 5) {
                    std::cout << "Enter Date (YYYY-MM-DD) [" << date << "]: ";
                    std::getline(std::cin, input);
                    if (input == "cancel") { step = -1; break; }
                    if (input == "<") { step--; continue; }
                    if (!input.empty()) date = input;
                    step++;
                } else if (step == 6) {
                    std::cout << "Enter Contact Info [" << contact << "]: ";
                    std::getline(std::cin, input);
                    if (input == "cancel") { step = -1; break; }
                    if (input == "<") { step--; continue; }
                    if (!input.empty()) contact = input;
                    step++;
                }
            }

            if (step == 7) {
                if (choice == 1) {
                    system.addLostItem(category, description, keywords, studentName, location, date, contact);
                    std::cout << "Lost item added successfully!\n";
                } else {
                    system.addFoundItem(category, description, keywords, studentName, location, date, contact);
                    std::cout << "Found item added successfully!\n";
                }
            } else {
                std::cout << "Operation cancelled.\n";
            }
        } else if (choice == 3) {
            system.printAllItems();
        } else if (choice == 4) {
            system.printMatches();
        } else if (choice == 5) {
            std::cout << "Exiting program...\n";
            break;
        } else {
            std::cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
