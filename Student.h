// Prevents duplicate inclusion of this header.
#ifndef STUDENT_H
#define STUDENT_H
#include <iostream>
#include <string>
// Makes the base class definition available for inheritance.
#include "User.h"

using namespace std;

//inheritage
// Public inheritance means a Student is a User and inherits its public interface.
class Student : public User {
    // Student-specific data can only be accessed directly by Student members and friends.
    private:
        // Stores the student's field of study.
        string major;
        // Stores a decimal GPA.
        double gpa;
        
    public:
        // defalut constructor
        // Default constructor sets the initial student values.
        Student();
        
        //pararmeterized constructor
        // Parameterized constructor initializes both inherited and student-specific information.
        Student(int id, const string& name, const string& email,
        const string& major, double gpa);
        
        //getters for student major and gpa
        // Returns the major without modifying the object.
        string getMajor() const;
        // Returns the GPA without modifying the object.
        double getGpa() const;
        
        //setters when students change their major or if gpa increases or decreases
        // Changes the major unless the input is blank.
        void setMajor(const string& newMajor);
        
        // Changes GPA only if it is within the allowed range.
        void setGpa(const double newGpa);
        
        //students behavior, chack if their academic standing is above, median, or
        //low average. using the Clarence function allows us to limit what the
        //student can do.
        // Calculates a standing label from GPA.
        string checkAcademicStanding() const;
        
        // Prints a description of permissions; it does not enforce them.
        void viewClarence() const;
        
        //We use override so we can change the 'User.h' Virtuals and modify it 
        //to fit with the correct inheritance class
        // override makes the compiler check that this matches the base virtual function.
        void displayInfo() const override;
        
        // Returns the Student role.
        string getRole() const override;
        
        // Converts the student into a comma-separated text record.
        string toCSV() const override;
        
};

#endif //End of STUDENT_H