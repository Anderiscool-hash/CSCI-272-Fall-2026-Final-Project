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


class UserNotFoundException : public runtime_error {
    public:
        // Passes an explanatory message to the parent exception constructor.
        UserNotFoundException(int id) : runtime_error("User with ID " + to_string(id) + " was not found."){}
};


class FileException : public runtime_error {
    public:
        // Builds an error message containing the filename.
        FileException(const string& fileName) : runtime_error("Could not open file: " + fileName){}
};



template <typename T>
// Returns a pointer to the matching object; the vector is passed by const reference to avoid copying.
T* findById(const vector<T*>& list, int id) {
    // Loops through indexes; size_t is the unsigned type used for container sizes.
    for (size_t i = 0; i < list.size(); i++) {
        // Arrow accesses a member through a pointer and compares the stored ID.
        if (list[i]->getID() == id){
            // Returns immediately when the matching pointer is found.
            return list[i];
        }
    }

    return nullptr;
}


template <typename T>
// Works with different numeric types such as int and double.
T readNumber(const string& prompt) {
    string input;
    cout << prompt;

    getline(cin, input);

    // Convert the input line into a stream.
    istringstream iss(input);
 
    T value;

    // extract a number.
    if (!(iss >> value)) {
        throw invalid_argument("Invalid number entered: \"" + input + "\"");
    }

    // removes whitespace
    iss >> ws;

    if( !iss.eof()) {
        throw invalid_argument("Extra data found after the number: \"" + input + "\"");
    }

    return value;
}

class UserManager {
    private:
        // Stores addresses of User objects. 
        vector<User*> users;  
        // Stores  to the CSV data file.
        string fileName;

        // Converts one CSV line into a new object created with new.
        User* createUserFromCSV(const string& line) const;

        // Collects and validates student input.
        void addStudentMenu();
        // Finds a user and changes name or email.
        void updateMenu();

    public:
        // Constructor receives the filename and attempts to load records.
        UserManager(const string& fileName);

        // The destructor deletes every object created with new.
        ~UserManager();

      
        // Deleting the copy constructor prevents two managers owning the same raw pointers.
        UserManager(const UserManager&) = delete;
        // Deleting copy assignment prevents another way of copying ownership.
        UserManager& operator = (const UserManager&) = delete;


        // rejects duplicate IDs.
        void addUser(User* newUser);
        // Deletes the matching user and removes its pointer.
        void removeUser(int id);
        // Returns a matching pointer
        User* searchById(int id) const;
        // Displays all user records through virtual functions.
        void displayAll() const;

        // File input and output
        void loadFromFile();
        // Writes the current collection to disk.
        void saveToFile() const;

    
        void run();
};

#endif  // End of USERMANAGER_H
