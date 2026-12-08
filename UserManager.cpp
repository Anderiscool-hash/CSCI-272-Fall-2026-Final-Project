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
// Provides ifstream for reading files and ofstream for writing files.
#include <fstream>
#include <vector>
#include "UserManager.h"

using namespace std;

// The initializer list sets the member from the parameter.
// Initializer list sets the member filename before the constructor body.
UserManager::UserManager(const string& fileName) : fileName(fileName) {
    // On the first run the file does not exist yet. We catch the error and start with an empty list instead of stopping.
    try {
        // Attempts to restore records when the manager is created.
        loadFromFile();
    }
    // Handles missing or inaccessible input files and continues with an empty list.
    catch (const FileException& e) {
        // Existing issue: this prints e.what() as literal text because it is inside the quotes.
        cerr << "[Notice] << e.what() << Starting with an empty list." << endl;
    }
}

// Runs when the manager is destroyed, including at the end of main.
UserManager::~UserManager() {
    // Every user was created with new, so each one must be deleted.
    for (size_t i = 0; i < users.size(); i++){
        // Frees the dynamically allocated object; virtual destructor selects the correct derived destructor.
        delete users[i];
    }
}

// Receives an allocated User-derived object and takes ownership.
void UserManager::addUser(User* newUser) {
    // Use the overloaded == from User.cpp to block duplicate IDs.
    for (size_t i = 0; i < users.size(); i++) {
        // Dereferences both pointers; calls overloaded equality to compare IDs.
        if (*users[i] == *newUser){
            // Saves the ID before deleting the rejected object.
            int id = newUser->getID();
            // Avoids leaking the rejected duplicate object.
            delete newUser;
            // Reports the duplicate to the caller's catch block.
            throw invalid_argument("A user with ID " + to_string(id) + " already exists.");
        }
    }
    // Appends the pointer to the vector if no duplicate was found.
    users.push_back(newUser);
}

// Searches for the requested ID and removes that record.
void UserManager::removeUser(int id){
    for (size_t i = 0; i < users.size(); i++) {
        if (users[i]->getID() == id){
            // Step 1: Free the object.
            // Frees the dynamically allocated object; virtual destructor selects the correct derived destructor.
            delete users[i];

            // Step 2: Remove the pointer from the vector.
            // Removes the pointer slot and shifts later vector elements left.
            users.erase(users.begin() + i);
            return;
        }
    }

    // Transfers control to the appropriate catch block if no match was found.
    throw UserNotFoundException(id);
}

User* UserManager::searchById(int id) const{
    // Use the template function from UserManager.h.
    // Compiler infers T as User and searches the vector.
    User* found = findById(users, id);

    // Checks the not-found signal from the template.
    if (found == nullptr) {
        // Transfers control to the appropriate catch block if no match was found.
        throw UserNotFoundException(id);
    }
    // Returns the existing object address, not a new copy.
    return found;
}

void UserManager::displayAll() const {
    // Checks whether there are zero records.
    if (users.empty()) {
        cout << "No users in the system." << endl;
        return;
    }

    // Polymorphism: users[i] is a User*, but displayInfo() runs the
    // version that belongs to the real object (Student, Admin, ...).

    for (size_t i = 0; i < users.size(); i++) {
        // Dynamic dispatch chooses Student::displayInfo for a Student object.
        users[i]->displayInfo();
        cout << "---------------" << endl;
    }
}

User* UserManager::createUserFromCSV(const string& line) const {
    // Convert one file line into a stream.
    // Makes one CSV text line readable field by field.
    istringstream record(line);
    // Stores six fields as text before numeric conversion.
    string role, idText, name, email, major, gpaText;

    // The third argument tells getline() where the current field ends.
    // Reads up to the next comma; subsequent calls continue from that position.
    getline(record, role, ',');
    getline(record, idText, ',');
    getline(record, name, ',');
    getline(record, email, ',');
    getline(record, major, ',');
    getline(record, gpaText, ',');

    // Parse the numbers with separate istringstreams.
    // Converts the ID field from text to an integer using extraction below.
    istringstream idStream(idText);
    // Converts the GPA field from text to a double using extraction below.
    istringstream gpaStream(gpaText);
    int id;
    double gpa;

    // Rejects fields where either numeric extraction fails; this does not check trailing text or GPA range.
    if (!(idStream >> id) || !(gpaStream >> gpa)) {
        throw invalid_argument("Bad ID or GPA in record.");
    }

    // The role decides which derived class to create. When teammates add Admin or Instructor, add an else if here.
    // Only Student records are supported by the current loader.
    if (role == "Student") {
        // Allocates an object on the heap and returns its address as User*.
        return new Student(id, name, email, major, gpa);
    }

    // Rejects unsupported roles.
    throw invalid_argument("Unknown role\"" + role + "\".");
}

void UserManager::loadFromFile() {
    // Opens the CSV file for input.
    ifstream inFile(fileName);

    // Checks whether opening the input file failed.
    if (!inFile) {
        throw FileException(fileName);
    }

    string line;

    // Reads one entire record per iteration until end of file or read failure.
    while (getline(inFile, line)) {

        // One bad line should not stop the whole load.
        try{
            // Creates a Student and inserts it using the duplicate-ID check.
            addUser(createUserFromCSV(line));
        }
        // Catches standard exceptions and derived exceptions by reference.
        catch(const exception& e) {
            cerr << "[Warning] Skipped a line: " << e.what() << endl;
        }
    }

    cout << "Loaded " << users.size() << " user(s) from " << fileName << endl;
}

void UserManager::saveToFile() const {
    // Opens the file for writing, replacing its previous contents by default.
    ofstream outFile(fileName);

    // Checks whether opening the output file failed.
    if (!outFile) {
        throw FileException(fileName);
    }
    
    // Polymorphism: each object writes its own line through toCSV().
    for (size_t i = 0; i < users.size(); i++) {
        // Uses each object's virtual CSV conversion and writes one line per user.
        outFile << users[i]->toCSV() << endl;
    }

    cout << "Saved " << users.size() << " user(s) to " << fileName << endl;
}

void UserManager::addStudentMenu() {
    // Explicitly requests integer input from the template.
    int id = readNumber<int>("Enter student ID: ");

    string name, email, major;
    cout << "Enter full name: ";
    // Reads the entire name, including spaces.
    getline(cin, name);

    cout << "Enter your email: ";
    getline(cin, email);

    cout << "Enter major: ";
    getline(cin, major);

    // Requests a decimal numeric value using the same template.
    double gpa = readNumber<double>("Enter GPA (0.0 - 4.0): ");

    // OR condition rejects GPA outside the inclusive 0 to 4 range.
    if (gpa < 0.0 || gpa > 4.0) {
        throw out_of_range("GPA must be between 0.0 and 4.0");
    }

    // Allocates a Student and passes ownership to the manager.
    addUser(new Student(id, name, email, major, gpa));
    cout << "Student added." << endl;
}

void UserManager::updateMenu(){
    // Explicitly requests integer input from the template.
    int id = readNumber<int>("Enter the ID of the user to update: ");
    // Gets the existing user's address; changes through this pointer affect the stored object.
    User* user = searchById(id);
    // Dereferences the pointer so the overloaded output operator prints the user.
    cout << "Current: " << *user << endl;

    string newName, newEmail;
    cout << "New name    : ";      // left black to keep
    getline(cin, newName);

    cout << "New email    : ";     // left blank to keep
    getline(cin, newEmail);

    // The setters in User.cpp ignore empty strings.
    // Setter ignores blank input, preserving the old name.
    user->setName(newName);
    // Setter ignores blank input, preserving the old email.
    user->setEmail(newEmail);

    cout << "User updated." << endl;
}

void UserManager::run() {
    // Controls whether the menu should continue.
    bool running = true;

    // Repeats the menu until running becomes false.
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
            // Reads and validates the menu selection.
            int choice = readNumber<int>("Choice: ");

            // Chooses a block based on the integer menu option.
            switch (choice) {
                // Collects data and adds a student.
                case 1:
                    addStudentMenu();
                    break;
                // Displays all stored users.
                case 2:
                    displayAll();
                    break;
                // Reads an ID, searches for it and displays the matching object.
                case 3:
                    searchById(readNumber<int>("Enter ID: "))->displayInfo();
                    break;
                // Updates a user's name and email.
                case 4:
                    updateMenu();
                    break;
                // Reads an ID and removes the matching record.
                case 5:
                    removeUser(readNumber<int>("Enter ID to remove: "));
                    cout << "User removed." << endl;
                    break;
                // Saves current records before exiting the loop.
                case 0:
                    saveToFile();
                    // Only reached if saveToFile succeeds.
                    running = false;
                    break;
                // Handles menu numbers outside the available options.
                default:
                    throw out_of_range("Menu choice must be between 0 and 5.");
            }
        }

        // Catches the specific missing-user exception before the general exception handler.
        catch (const UserNotFoundException& e) {
            cerr << "[Not found] " << e.what() << endl;
        }

        // Catches standard exceptions and derived exceptions by reference.
        catch(const exception& e) {
            // Prints the exception message; the loop continues so the user can retry.
            cerr << "[Error] " << e.what() << endl;
        }
    }
}