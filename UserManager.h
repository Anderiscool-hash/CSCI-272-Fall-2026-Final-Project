/* UserManager.h - written by: Samiul Islam
This file demonstrates:
    - A manager class that stores users in a vector of base-class pointers
    - Custom exception classes for missing users and file errors
    - A template function for searching any list of pointers by ID
    - A template function for reading and validating numeric input
    - Copy control for a class that owns dynamically created objects
*/

// Header guard prevents duplicate definitions.
#ifndef USERMANAGER_H
#define USERMANAGER_H
#include <iostream>
#include <string>
// Provides the resizable container that stores pointers.
#include <vector>
// Provides streams for converting text into numbers.
#include <sstream>
// Provides standard exceptions such as runtime_error and invalid_argument.
#include <stdexcept>
#include "User.h"
#include "Student.h"

using namespace std;

//custom exception - thrown when we look for an ID that is not in the system
// Custom exception inherits runtime_error so it works with standard exception handling.
class UserNotFoundException : public runtime_error {
    public:
        // Passes an explanatory message to the parent exception constructor.
        UserNotFoundException(int id) : runtime_error("User with ID " + to_string(id) + " was not found."){}
};

// custom exception: thrown when a file cannot be opened.
// Custom exception for failure to open the data file.
class FileException : public runtime_error {
    public:
        // Builds an error message containing the filename.
        FileException(const string& fileName) : runtime_error("Could not open file: " + fileName){}
};

// Templates must be written in the header so the compiler can see them.
// T is a placeholder type selected by the compiler when the function is used.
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

    // Signals that no matching object exists.
    return nullptr;
}

// Template function: read one number from the keyboard.
// T is a placeholder type selected by the compiler when the function is used.
template <typename T>
// Works with different numeric types such as int and double.
T readNumber(const string& prompt) {
    string input;
    cout << prompt;
    // Reads a whole line including any spaces, avoiding leftover newline issues.
    getline(cin, input);

    // Convert the input line into a stream.
    // Treats the input text like a stream for numeric extraction.
    istringstream iss(input);
    // Creates a variable of the requested numeric type.
    T value;

    // Step 1: Try to extract a number.
    // Extraction fails if the input cannot be interpreted as the requested number.
    if (!(iss >> value)) {
        throw invalid_argument("Invalid number entered: \"" + input + "\"");
    }

    // Step 2: Skip trailing whitespace and check for extra data. Rejects input such as 12abc.
    // Consumes trailing whitespace before checking for extra characters.
    iss >> ws;

    // Rejects remaining characters after the numeric value.
    if( !iss.eof()) {
        throw invalid_argument("Extra data found after the number: \"" + input + "\"");
    }

    // Returns the validated number to the caller.
    return value;
}

class UserManager {
    private:
        // Stores addresses of User-derived objects. Only Student is implemented in the current project.
        vector<User*> users;  // Base-class pointers let one vector hold Students, Admins, and others.
        // Stores the path to the CSV data file.
        string fileName;

        // Converts one CSV line into a new object created with new.
        // Private helper converts a text record into a dynamically allocated user.
        User* createUserFromCSV(const string& line) const;

        // Collects and validates student input.
        void addStudentMenu();
        // Finds a user and changes name or email.
        void updateMenu();

    public:
        // Constructor receives the filename and attempts to load records.
        UserManager(const string& fileName);

        // The destructor deletes every object created with new.
        // Destructor releases objects owned by the manager.
        ~UserManager();

        // The manager owns the pointers, so a copy would delete them twice. Turned off to prevent that.
        // Constructor receives the filename and attempts to load records.
        // Deleting the copy constructor prevents two managers owning the same raw pointers.
        UserManager(const UserManager&) = delete;
        // Deleting copy assignment prevents another way of copying ownership.
        UserManager& operator = (const UserManager&) = delete;

        // Core features
        // Takes ownership of the pointer and rejects duplicate IDs.
        void addUser(User* newUser);
        // Deletes the matching user and removes its pointer.
        void removeUser(int id);
        // Returns a matching pointer or throws an exception.
        User* searchById(int id) const;
        // Displays all user records through virtual functions.
        void displayAll() const;

        // File input and output
        // Reads stored CSV records into memory.
        void loadFromFile();
        // Writes the current collection to disk.
        void saveToFile() const;

        // Only main() needs to call this function.
        // Runs the interactive menu until save and exit succeeds.
        void run();
};

#endif  // End of USERMANAGER_H