#include <iostream>
#include <string>
#include "User.h"

using namespace std;

//regular default constructor
User::User(){
    id = 0;
    name = "";
    email = "";
}

//paratmeterized constructor
//assigned the parameter to itself. 'this->id' means the
//class member, so now the values are actually saved.
User::User(int id, const string& name, const string& email) {
    this->id = id;
    this->name = name;
    this->email = email;
}


User::~User() {
}

//getters for our protected ints and strings
int User::getID() const{
    return id;
}

string User::getName() const{
    return name;
}

string User::getEmail() const{
    return email;
}

//using setters to change old names or emails. Using the if statments, if newName
//does not show up with an empty selection then that means the user has change
//their Name or Email
void User::setName(const string& newName) {
    if(!newName.empty()) {
        name = newName;
    }
}

void User::setEmail(const string& newEmail) {
    if(!newEmail.empty()) {
        email = newEmail;
    }
}

//overload == operators, which will compare if the user matches with the correct
//ID assign to the user
bool User::operator==(const User& other) const {
    return this->id == other.id;   //FIX: added the missing semicolon
}

//When assigning our friendship function, it makes our printing out faster. We use
//the '<<' for printing out and connecting ostream and User. 'os' is a differnt
//saying for 'cout'.
ostream& operator<<(ostream& os, const User& user) {
    os << "[" << user.getRole() << "] ID: " << user.id << " | Name: "
       << user.name << " | Email: " << user.email;
    return os;
}