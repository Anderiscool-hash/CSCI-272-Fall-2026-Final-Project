/* UserManager.h - written by: Samiul Islam
This file demonstrates:
    - A manager class that stores users in a vector of base-class pointers
    - Custom exception classes for missing users and file errors
    - A template function for searching any list of pointers by ID
    - A template function for reading and validating numeric input
    - Copy control for a class that owns dynamically created objects
*/

#ifndef USERMANAGER_H
#define USERMANAGER_H
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
#include "User.h"
#include "Student.h"

using namespace std;

//custom exception - thrown when we look for an ID that is not in the system
class UserNotFoundException : public runtime_error {
    public:
        UserNotFoundException(int id) : runtime_error("User with ID " + to_string(id) + " was not found."){}
};

// custom exception: thrown when a file cannot be opened.
class FileException : public runtime_error {
    public:
        FileException(const string& fileName) : runtime_error("Could not open file: " + fileName){}
};

// Templates must be written in the header so the compiler can see them.
template <typename T>
T* findById(const vector<T*>& list, int id) {
    for (size_t i = 0; i < list.size(); i++) {
        if (list[i]->getID() == id){
            return list[i];
        }
    }

    return nullptr;
}

// Template function: read one number from the keyboard.
template <typename T>
T readNumber(const string& prompt) {
    string input;
    cout << prompt;
    getline(cin, input);

    // Convert the input line into a stream.
    istringstream iss(input);
    T value;

    // Step 1: Try to extract a number.
    if (!(iss >> value)) {
        throw invalid_argument("Invalid number entered: \"" + input + "\"");
    }

    // Step 2: Skip trailing whitespace and check for extra data. Rejects input such as 12abc.
    iss >> ws;

    if( !iss.eof()) {
        throw invalid_argument("Extra data found after the number: \"" + input + "\"");
    }

    return value;
}

class UserManager {
    private:
        vector<User*> users;  // Base-class pointers let one vector hold Students, Admins, and others.
        string fileName;

        // Converts one CSV line into a new object created with new.
        User* createUserFromCSV(const string& line) const;

        void addStudentMenu();
        void updateMenu();

    public:
        UserManager(const string& fileName);

        // The destructor deletes every object created with new.
        ~UserManager();

        // The manager owns the pointers, so a copy would delete them twice. Turned off to prevent that.
        UserManager(const UserManager&) = delete;
        UserManager& operator = (const UserManager&) = delete;

        // Core features
        void addUser(User* newUser);
        void removeUser(int id);
        User* searchById(int id) const;
        void displayAll() const;

        // File input and output
        void loadFromFile();
        void saveToFile() const;

        // Only main() needs to call this function.
        void run();
};

#endif  // End of USERMANAGER_H