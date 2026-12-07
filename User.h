#ifndef USER_H
#define USER_H
#include <iostream>
#include <string>

using namespace std;
class User{
    // Used protected in the class because only the user knows their own login
    //credentials
    protected:
        int id;
        string name;
        string email;

    public:
        //Make constructors
        User();

        User(int id, const string& name, const string& email);

        // Destructor is now virtual. The manager deletes Students through
        //a User* pointer, and without 'virtual' that is undefined behavior.
        virtual ~User();

        //using getters because id,name,and email are protected
        int getID() const;
        string getName() const;
        string getEmail() const;

        //setters can help us update the users with new info
        void setName(const string& newName);
        void setEmail(const string& newEmail);

        //adding virtuals will allow inherticnace classes to be called on easily
        //while using pointers. virtuals are listed as '= 0' because each other
        //class that will inherit the default 'User.h' will write its own verison
        //depending how high of a clarence they have, student having the lowest.
        virtual void displayInfo() const = 0;
        virtual string getRole() const = 0;
        virtual string toCSV() const = 0;

        //operator overloading
        bool operator==(const User& other) const;

        //friend operator
        friend ostream& operator<<(ostream& os, const User& user);

};

#endif //USER_H has ended