#include <iostream>
#include <string>
#include <sstream>
#include "Student.h"

using namespace std;

//default constructor - calls the User default constructor first
Student::Student() : User() {
    major = "Undeclared";
    gpa = 0.0;
}

//parameterized constructor - id, name and email are passed up to User,
//major and gpa are saved here in Student
Student::Student(int id, const string& name, const string& email,
                 const string& major, double gpa) : User(id, name, email) {
    this->major = major;
    this->gpa = gpa;
}

//getters
string Student::getMajor() const {
    return major;
}

double Student::getGpa() const {
    return gpa;
}

//setters - same idea as User: an empty major is ignored,
//and the gpa must stay between 0.0 and 4.0
void Student::setMajor(const string& newMajor) {
    if (!newMajor.empty()) {
        major = newMajor;
    }
}

void Student::setGpa(const double newGpa) {
    if (newGpa >= 0.0 && newGpa <= 4.0) {
        gpa = newGpa;
    }
}

//academic standing based on gpa
string Student::checkAcademicStanding() const {
    if (gpa >= 3.5) {
        return "Above Average (Dean's List)";
    }
    else if (gpa >= 2.0) {
        return "Average (Good Standing)";
    }
    else {
        return "Low Average (Academic Probation)";
    }
}

//clarence - students have the lowest level, so they can only do a few things
void Student::viewClarence() const {
    cout << "Clarence Level: 1 (Student - lowest)" << endl;
    cout << "  - View own profile and grades" << endl;
    cout << "  - Register for courses" << endl;
    cout << "  - Cannot edit other users or system records" << endl;
}

//override of the User virtual - prints everything, including student fields
void Student::displayInfo() const {
    cout << *this << endl;   //uses the overloaded << from User.cpp
    cout << "  Major: " << major << " | GPA: " << gpa
         << " | Standing: " << checkAcademicStanding() << endl;
}

//override - tells the program what type of user this is
string Student::getRole() const {
    return "Student";
}

//override - turns the student into one CSV line for saving to the file.
//stringstream builds the line. Format:
//Student,ID,Name,Email,Major,GPA
string Student::toCSV() const {
    stringstream ss;
    ss << getRole() << "," << id << "," << name << "," << email << ","
       << major << "," << gpa;
    return ss.str();
}