
#ifndef STUDENT_H
#define STUDENT_H
#include <iostream>
#include <string>
#include "User.h"

using namespace std;
// inheritance means a Student is a User and inherits 
class Student : public User {
   
    private:
        // Stores the student's field of study.
        string major;
        // Stores a decimal GPA.
        double gpa;
        
    public:
        // Default constructor sets the initial student values.
        Student();
        // Parameterized constructor initializes both inherited and student-specific information.
        Student(int id, const string& name, const string& email,
        const string& major, double gpa);
        
    
        // Returns the major without modifying the object.
        string getMajor() const;
        // Returns the GPA without modifying the object.
        double getGpa() const;
        
        // Changes the major unless the input is blank.
        void setMajor(const string& newMajor);
        
        // Changes GPA only if it is within the allowed range.
        void setGpa(const double newGpa);
        
 
        // Calculates a standing label from GPA.
        string checkAcademicStanding() const;
        
        // Prints a description of permissions; it does not enforce them.
        void viewClarence() const;
        
   
        // override makes the compiler check that this matches the base virtual function.
        void displayInfo() const override;
        
        // Returns the Student role.
        string getRole() const override;
        
        // Converts the student into a comma separated text record.
        string toCSV() const override;
        
};

#endif //End of STUDENT_H
