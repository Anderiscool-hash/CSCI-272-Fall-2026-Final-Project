/* UserManager.cpp - written by: Samiul Islam
This file demonstrates:
    - Adding, searching, updating, and removing users
    - Polymorphism through base-class pointers (displayInfo, toCSV)
    - Reading records from a CSV file with istringstream and getline()
    - Saving records back to the file for persistence across runs
    - Recovering from errors with try/catch
*/

#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <vector>
#include "UserManager.h"

using namespace std;

// The initializer list sets the member from the parameter.
UserManager::UserManager(const string& fileName) : fileName(fileName) {
    // On the first run the file does not exist yet. We catch the error and start with an empty list instead of stopping.
    try {
        loadFromFile();
    }
    catch (const FileException& e) {
        cerr << "[Notice] << e.what() << Starting with an empty list." << endl;
    }
}

UserManager::~UserManager() {
    // Every user was created with new, so each one must be deleted.
    for (size_t i = 0; i < users.size(); i++){
        delete users[i];
    }
}

void UserManager::addUser(User* newUser) {
    // Use the overloaded == from User.cpp to block duplicate IDs.
    for (size_t i = 0; i < users.size(); i++) {
        if (*users[i] == *newUser){
            int id = newUser->getID();
            delete newUser;
            throw invalid_argument("A user with ID " + to_string(id) + " already exists.");
        }
    }
    users.push_back(newUser);
}

void UserManager::removeUser(int id){
    for (size_t i = 0; i < users.size(); i++) {
        if (users[i]->getID() == id){
            // Step 1: Free the object.
            delete users[i];

            // Step 2: Remove the pointer from the vector.
            users.erase(users.begin() + i);
            return;
        }
    }

    throw UserNotFoundException(id);
}

User* UserManager::searchById(int id) const{
    // Use the template function from UserManager.h.
    User* found = findById(users, id);

    if (found == nullptr) {
        throw UserNotFoundException(id);
    }
    return found;
}

void UserManager::displayAll() const {
    if (users.empty()) {
        cout << "No users in the system." << endl;
        return;
    }

    // Polymorphism: users[i] is a User*, but displayInfo() runs the
    // version that belongs to the real object (Student, Admin, ...).

    for (size_t i = 0; i < users.size(); i++) {
        users[i]->displayInfo();
        cout << "---------------" << endl;
    }
}

User* UserManager::createUserFromCSV(const string& line) const {
    // Convert one file line into a stream.
    istringstream record(line);
    string role, idText, name, email, major, gpaText;

    // The third argument tells getline() where the current field ends.
    getline(record, role, ',');
    getline(record, idText, ',');
    getline(record, name, ',');
    getline(record, email, ',');
    getline(record, major, ',');
    getline(record, gpaText, ',');

    // Parse the numbers with separate istringstreams.
    istringstream idStream(idText);
    istringstream gpaStream(gpaText);
    int id;
    double gpa;

    if (!(idStream >> id) || !(gpaStream >> gpa)) {
        throw invalid_argument("Bad ID or GPA in record.");
    }

    // The role decides which derived class to create. When teammates add Admin or Instructor, add an else if here.
    if (role == "Student") {
        return new Student(id, name, email, major, gpa);
    }

    throw invalid_argument("Unknown role\"" + role + "\".");
}

void UserManager::loadFromFile() {
    ifstream inFile(fileName);

    if (!inFile) {
        throw FileException(fileName);
    }

    string line;

    while (getline(inFile, line)) {

        // One bad line should not stop the whole load.
        try{
            addUser(createUserFromCSV(line));
        }
        catch(const exception& e) {
            cerr << "[Warning] Skipped a line: " << e.what() << endl;
        }
    }

    cout << "Loaded " << users.size() << " user(s) from " << fileName << endl;
}

void UserManager::saveToFile() const {
    ofstream outFile(fileName);

    if (!outFile) {
        throw FileException(fileName);
    }
    
    // Polymorphism: each object writes its own line through toCSV().
    for (size_t i = 0; i < users.size(); i++) {
        outFile << users[i]->toCSV() << endl;
    }

    cout << "Saved " << users.size() << " user(s) to " << fileName << endl;
}

void UserManager::addStudentMenu() {
    int id = readNumber<int>("Enter student ID: ");

    string name, email, major;
    cout << "Enter full name: ";
    getline(cin, name);

    cout << "Enter your email: ";
    getline(cin, email);

    cout << "Enter major: ";
    getline(cin, major);

    double gpa = readNumber<double>("Enter GPA (0.0 - 4.0): ");

    if (gpa < 0.0 || gpa > 4.0) {
        throw out_of_range("GPA must be between 0.0 and 4.0");
    }

    addUser(new Student(id, name, email, major, gpa));
    cout << "Student added." << endl;
}

void UserManager::updateMenu(){
    int id = readNumber<int>("Enter the ID of the user to update: ");
    User* user = searchById(id);
    cout << "Current: " << *user << endl;

    string newName, newEmail;
    cout << "New name    : ";      // left black to keep
    getline(cin, newName);

    cout << "New email    : ";     // left blank to keep
    getline(cin, newEmail);

    // The setters in User.cpp ignore empty strings.
    user->setName(newName);
    user->setEmail(newEmail);

    cout << "User updated." << endl;
}

void UserManager::run() {
    bool running = true;

    while(running) {
        cout << "\n----SCHOOL USER SYSTEM----\n";
        cout << "1. Add student" << endl;
        cout << "2. Display all users" << endl;
        cout << "3. Search by ID" << endl;
        cout << "4. Updated user" << endl;
        cout << "5. Remove user" << endl;
        cout << "0. Save and Exit" << endl;

        // Every menu action runs inside one try block.
        // Bad input or a wrong ID prints a message and the menu returns.
        try {
            int choice = readNumber<int>("Choice: ");

            switch (choice) {
                case 1:
                    addStudentMenu();
                    break;
                case 2:
                    displayAll();
                    break;
                case 3:
                    searchById(readNumber<int>("Enter ID: "))->displayInfo();
                    break;
                case 4:
                    updateMenu();
                    break;
                case 5:
                    removeUser(readNumber<int>("Enter ID to remove: "));
                    cout << "User removed." << endl;
                    break;
                case 0:
                    saveToFile();
                    running = false;
                    break;
                default:
                    throw out_of_range("Menu choice must be between 0 and 5.");
            }
        }

        catch (const UserNotFoundException& e) {
            cerr << "[Not found] " << e.what() << endl;
        }

        catch(const exception& e) {
            cerr << "[Error] " << e.what() << endl;
        }
    }
}