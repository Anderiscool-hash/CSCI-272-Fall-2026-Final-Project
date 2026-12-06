#include <iostream>
#include <sstream>
#include "Student.h"

using namespace std;

//The defalut constructor
Student::Student() : User(), major(" "), gpa(0.0){

}

//parameterized constructor
Student::Student(int id, const string& name, const string& email,
                 const string& major, double gpa) : User(id, name, email),
                 major(major), gpa(gpa) {
                     
                 }

//getters
string Student::getMajor() const {
    return major;
}

double Student::getGpa() const {
    return gpa;
}

//setters
void Student::setMajor(const string& newMajor) {
    if(!newMajor.empty()){
        major = newMajor;
    }
}

void Student::setGpa(const double newGpa) {
    if(newGpa >= 0.0 && newGpa <= 4.0){
        gpa = newGpa;
    }
}

//student behaviors. Note that student will not be able to change thier behavior
//on their own system because they are not aurthorize.
string Student::checkAcademicStanding() const {
    if(gpa >= 3.5){
        return "Dean's list.";
    } else if (gpa >= 2.0){
        return "Good academic standing.";
    } else {
        return "Academic Probation";
    }
}

void Student::viewClarence() const {
    cout << "Student Actions: View enrolled courses, Check GPA, Submit assignments. " << endl;
}

//override virtual Functions
void Student::displayInfo() const {
cout << "=== Student Details ===" << endl;
cout << "ID: " << id << " | Name: " << name << " | Email: " << email << endl;
cout << "Major: " << major << " | GPA: " << gpa << endl;
cout << "Standing: " << checkAcademicStanding() << endl;
}

string Student::getRole() const {
    return "Student";
}

string Student::toCSV() const {
    stringstream ss;
    ss << "Student, " << id << ", " << name << ", " << email << ", " << major
       << ", " << gpa;
    return ss.str();
}
