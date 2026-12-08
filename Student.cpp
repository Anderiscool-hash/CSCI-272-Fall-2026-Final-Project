#include <iostream>
#include <string>
//  stringstream for CSV text.
#include <sstream>
#include "Student.h"

using namespace std;

// constructor - calls default constructor 
// initializing Student fields.
Student::Student() : User() {
    // Default  declared field.
    major = "Undeclared";
    // Default GPA.
    gpa = 0.0;
}

//parameterized constructor - id, name and email are passed up to User,
//major and gpa are saved here in Student
// the initializer list calls User
Student::Student(int id, const string& name, const string& email,
                 const string& major, double gpa) : User(id, name, email) {
    // Stores major 
    this->major = major;
    // Stores  GPA
    this->gpa = gpa;
}


// Returns the current major.
string Student::getMajor() const {
    return major;
}

// Returns the current GPA.
double Student::getGpa() const {
    return gpa;
}

//an empty major is ignored,
void Student::setMajor(const string& newMajor) {
    // Prevents blank from replacing the major.
    if (!newMajor.empty()) {
        major = newMajor;
    }
}

void Student::setGpa(const double newGpa) {
    // Both comparisons must be true because AND.
    if (newGpa >= 0.0 && newGpa <= 4.0) {
        gpa = newGpa;
    }
}

//academic standing based on gpa
string Student::checkAcademicStanding() const {
    // Checks the highest threshold first.
    if (gpa >= 3.5) {
        return "Above Average (Dean's List)";
    }
    // Reached only below 3.5, so this covers GPA 2.0 through below 3.5.
    else if (gpa >= 2.0) {
        return "Average (Good Standing)";
    }
    // All GPAs below 2.0 
    else {
        return "Low Average (Academic Probation)";
    }
}


// Displays 
void Student::viewClarence() const {
    cout << "Clarence Level: 1 (Student - lowest)" << endl;
    cout << "  - View own profile and grades" << endl;
    cout << "  - Register for courses" << endl;
    cout << "  - Cannot edit other users or system records" << endl;
}

//override  User virtual - prints everything, including student fields
void Student::displayInfo() const {
    // 
    cout << *this << endl;   //uses the overloaded << from User.cpp
    // Adds the student-specific fields and  standing.
    cout << "  Major: " << major << " | GPA: " << gpa
         << " | Standing: " << checkAcademicStanding() << endl;
}

//override - tells the program what type of user this is
string Student::getRole() const {
    // Identifies the derived type for display and CSV loading.
    return "Student";
}

//override - turns the student into one CSV line for saving to the file.
//stringstream builds the line. Format:
//Student,ID,Name,Email,Major,GPA
string Student::toCSV() const {
    // Creates an in memory stream rather than writing directly to a file.
    stringstream ss;
    //  six comma separated fields in the order the loader expects.
    ss << getRole() << "," << id << "," << name << "," << email << ","
       << major << "," << gpa;
    // Extracts the completed stream contents as a string.
    return ss.str();
}
