#include <iostream>
#include <string>
// Provides stringstream for building CSV text.
#include <sstream>
#include "Student.h"

using namespace std;

//default constructor - calls the User default constructor first
// Calls the base constructor before initializing Student fields.
Student::Student() : User() {
    // Default major for a student with no declared field.
    major = "Undeclared";
    // Default GPA.
    gpa = 0.0;
}

//parameterized constructor - id, name and email are passed up to User,
//major and gpa are saved here in Student
// The initializer list calls User(id, name, email) before the body runs.
Student::Student(int id, const string& name, const string& email,
                 const string& major, double gpa) : User(id, name, email) {
    // Stores the supplied major in the current student.
    this->major = major;
    // Stores the supplied GPA; this constructor itself does not validate the range.
    this->gpa = gpa;
}

//getters
// Returns the current major.
string Student::getMajor() const {
    return major;
}

// Returns the current GPA.
double Student::getGpa() const {
    return gpa;
}

//setters - same idea as User: an empty major is ignored,
//and the gpa must stay between 0.0 and 4.0
void Student::setMajor(const string& newMajor) {
    // Prevents blank input from replacing the major.
    if (!newMajor.empty()) {
        major = newMajor;
    }
}

void Student::setGpa(const double newGpa) {
    // Both comparisons must be true because && means AND.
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
    // All GPAs below 2.0 reach this branch.
    else {
        return "Low Average (Academic Probation)";
    }
}

//clarence - students have the lowest level, so they can only do a few things
// Displays stated permissions only; no authentication or access checks are performed here.
void Student::viewClarence() const {
    cout << "Clarence Level: 1 (Student - lowest)" << endl;
    cout << "  - View own profile and grades" << endl;
    cout << "  - Register for courses" << endl;
    cout << "  - Cannot edit other users or system records" << endl;
}

//override of the User virtual - prints everything, including student fields
void Student::displayInfo() const {
    // Dereferences this to pass the current object to the overloaded output operator.
    cout << *this << endl;   //uses the overloaded << from User.cpp
    // Adds the student-specific fields and computed standing.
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
    // Creates an in-memory stream rather than writing directly to a file.
    stringstream ss;
    // Builds six comma-separated fields in the order the loader expects.
    ss << getRole() << "," << id << "," << name << "," << email << ","
       << major << "," << gpa;
    // Extracts the completed stream contents as a string.
    return ss.str();
}