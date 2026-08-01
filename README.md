# Lost and Found System - CPE 302 Group Project

Welcome to the **Lost and Found System**! This is a group project built for CPE 302. It's a C++ application that provides both a Command-Line Interface (CLI) and a web-based interface to manage lost and found items.

## 🚀 Features
- **Add Lost/Found Items**: Easily report items that have been lost or found.
- **Match Items**: The system automatically calculates matching scores between lost and found items based on descriptions and keywords to help reunite owners with their belongings.
- **Command-Line Interface**: Fast and easy terminal-based menu.
- **Web Interface (API)**: A built-in server running on `localhost:8080` serves a frontend and provides a REST API to interact with the system from a web browser.
- **Data Attributes**: Each item records its category, description, keywords, student name, location, date, and contact information.

## 📂 Code Breakdown (How it Works)

Here is a simple breakdown of the main components in the `CPEPROJECT` folder so you can present it easily:

### 1. `Item.h`
This file defines what an "Item" is in our system.
- It uses a `struct` called `Item`.
- It tracks all the details of an item: `id`, `status` (LOST or FOUND), `category`, `description`, `keywords`, `studentName`, `location`, `date`, and `contact`.

### 2. `MatcherSystem.h` & `MatcherSystem.cpp`
This is the **"Brain"** of the system.
- It manages two lists (Vectors) in memory: one for `lostItems` and one for `foundItems`.
- **Adding Items**: It has functions like `addLostItem()` and `addFoundItem()` to save items to the lists.
- **Matching Logic**: It contains a `calculateMatchScore()` function that compares keywords and descriptions to see if a lost item matches a found item.
- **JSON Export**: It can convert the item lists and matches into JSON format using `getItemsJson()` and `getMatchesJson()` so the web server can send them to the frontend.
- **Concurrency**: It uses a `std::mutex` to ensure that adding items from the command line and the web server at the same time doesn't cause crashes.

### 3. `SimpleServer.h`
This is the **Web Server**.
- It uses standard Windows sockets (`winsock2.h`) to listen for HTTP requests on port 8080.
- **Routing**: It checks the URL path (e.g., `/api/items` or `/api/matches`) and decides what to do.
- **Static Files**: If someone asks for a regular file (like `index.html`), it reads it from the `./public` folder and sends it back.
- **API Endpoints**: If someone sends a POST request to `/api/items/lost`, it reads the JSON data, extracts the fields, and tells the `MatcherSystem` to add the item.

### 4. `main.cpp`
This is the **Entry Point** of the application.
- It creates the `MatcherSystem`.
- It starts the `SimpleServer` in a **background thread** using `std::thread`. This means the web server runs simultaneously with the command-line menu without freezing it.
- It runs a `while` loop that displays the CLI menu, asks the user for input, and processes their choices.

### 5. `public/` (Folder)
This directory contains the web frontend (HTML, CSS, JavaScript) that the `SimpleServer` serves to the user's browser.

## 🛠️ How to Run
1. Run the `build.bat` script to compile the C++ source files into an executable.
2. Run the resulting executable.
3. You can interact with the system via the terminal menu.
4. You can also open a web browser and go to `http://localhost:8080` to use the web interface.

## 👥 Group Members
*(Add your group members here)*
