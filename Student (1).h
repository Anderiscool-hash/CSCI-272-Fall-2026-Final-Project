#ifndef STUDENT_H
#define STUDENT_H
#include <iostream>
#include <string>
#include "User.h"

using namespace std;

//inheritage
class Student : public User {
    private:
        string major;
        double gpa;
        
    public:
        // defalut constructor
        Student();
        
        //pararmeterized constructor
        Student(int id, const string& name, const string& email,
        const string& major, double gpa);
        
        //getters for student major and gpa
        string getMajor() const;
        double getGpa() const;
        
        //setters when students change their major or if gpa increases or decreases
        void setMajor(const string& newMajor);
        
        void setGpa(const double newGpa);
        
        //students behavior, chack if their academic standing is above, median, or
        //low average. using the Clarence function allows us to limit what the
        //student can do.
        string checkAcademicStanding() const;
        
        void viewClarence() const;
        
        //We use override so we can change the 'User.h' Virtuals and modify it 
        //to fit with the correct inheritance class
        void displayInfo() const override;
        
        string getRole() const override;
        
        string toCSV() const override;
        
};

#endif //End of STUDENT_H