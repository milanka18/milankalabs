#pragma once

#include "Contact.h"
#include <vector>
using namespace std;

class PhoneBook {
private:
    vector<Contact> contacts;

public:
    void addContact(const Contact& contact);
    void removeContact(const std::string& email);
    vector<Contact> findContacts(const string& name) const;
    vector<Contact> getAllContacts() const { return contacts; }
    int getCount() const { return contacts.size(); }
    bool exists(const string& email) const;
};
 
