// Header guard prevents the same class definition from being included twice.
#ifndef USER_H
#define USER_H
// Provides ostream for the overloaded output operator.
#include <iostream>
// Provides the string type.
#include <string>

using namespace std;
// Abstract base class: shares common data and behavior with derived classes.
class User{
    // Used protected in the class because only the user knows their own login
    //credentials
    // Accessible inside User and derived classes, not directly from outside. This is not a login security mechanism.
    protected:
        // Unique identifier used to compare and search users.
        int id;
        // Stores the user's name.
        string name;
        // Stores the user's email.
        string email;

    // Functions accessible to other parts of the program.
    public:
        //Make constructors
        // Default constructor initializes an empty user base.
        User();

        // Parameterized constructor accepts initial values; const references avoid copies and prevent modification of arguments.
        User(int id, const string& name, const string& email);

        // Destructor is now virtual. The manager deletes Students through
        //a User* pointer, and without 'virtual' that is undefined behavior.
        // Virtual destructor ensures correct destruction through a User pointer.
        virtual ~User();

        //using getters because id,name,and email are protected
        // Returns the ID; trailing const means the method does not modify the object.
        int getID() const;
        // Returns a copy of the name.
        string getName() const;
        // Returns a copy of the email.
        string getEmail() const;

        //setters can help us update the users with new info
        // Updates the name if the supplied string is not empty.
        void setName(const string& newName);
        // Updates the email if the supplied string is not empty.
        void setEmail(const string& newEmail);

        //adding virtuals will allow inherticnace classes to be called on easily
        //while using pointers. virtuals are listed as '= 0' because each other
        //class that will inherit the default 'User.h' will write its own verison
        //depending how high of a clarence they have, student having the lowest.
        // Pure virtual function: derived classes must implement it. User cannot be instantiated directly.
        virtual void displayInfo() const = 0;
        // Returns the actual role through dynamic dispatch.
        virtual string getRole() const = 0;
        // Requires derived classes to provide a file-ready record.
        virtual string toCSV() const = 0;

        //operator overloading
        // Overloads equality so two users are compared by ID.
        bool operator==(const User& other) const;

        //friend operator
        // Non-member friend function can access protected fields and returns the stream for chained output.
        friend ostream& operator<<(ostream& os, const User& user);

};

#endif //USER_H has ended