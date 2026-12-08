#include <iostream>
#include <string>
#include "User.h"

using namespace std;

//regular default constructor    
User::User(){
    // Sets the default identifier.
    id = 0;
    // Starts with no name.
    name = "";
    // Starts with no email.
    email = "";
}

//paratmeterized constructor
//assigned the parameter to itself. 'this->id' means the
//class member, so now the values are actually saved.
User::User(int id, const string& name, const string& email) {
    // this points to the current object; distinguishes the member from the parameter.
    this->id = id;
    // Copies the supplied name into the current object's field.
    this->name = name;
    // Copies the supplied email into the current object's field.
    this->email = email;
}


//  destructor 
User::~User() {
}

//getters for our protected ints and strings
int User::getID() const{
    return id;
}

// Returns the stored name.
string User::getName() const{
    return name;
}

// Returns the stored email.
string User::getEmail() const{
    return email;
}

//using setters to change old names or emails
void User::setName(const string& newName) {
    // The ! means not; blank input leaves the original value unchanged.
    if(!newName.empty()) {
        name = newName;
    }
}

// Accepts a new email; it does not validate email format.
void User::setEmail(const string& newEmail) {
    // Only replaces the existing email when input is nonempty.
    if(!newEmail.empty()) {
        email = newEmail;
    }
}

//overload == operators, which will compare if the user matches with the correct
//ID assign to the user
bool User::operator==(const User& other) const {
    return this->id == other.id;   //FIX: added the missing semicolon
}

// Allows cout << user or another output stream to print a User.
ostream& operator<<(ostream& os, const User& user) {
    // getRole is virtual, so a Student returns Student even when passed as User&.
    os << "[" << user.getRole() << "] ID: " << user.id << " | Name: "
       << user.name << " | Email: " << user.email;
    // Returns the same stream by reference so << endl and other output can follow.
    return os;
}
