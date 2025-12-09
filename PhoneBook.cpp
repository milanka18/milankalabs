#include "PhoneBook.h"
using namespace std;

void PhoneBook::addContact(const Contact& contact) {
    contacts.push_back(contact);
}

void PhoneBook::removeContact(const string& email) {
    size_t index_remove = contacts.size();
    for (int i = 0; i < contacts.size(); i++) {
        if (contacts[i].getEmail() == email) {
            index_remove = i;
            break;
        }
    }
    if (index_remove < contacts.size()) {
        for (size_t i = index_remove; i < contacts.size() - 1; i++) {
            contacts[i] = contacts[i + 1];
        }
        contacts.pop_back();
    }
}

vector<Contact> PhoneBook::findContacts(const string& name) const {
    vector<Contact> found_contacts;

    for (size_t i = 0; i < contacts.size(); i++) {
        string first= contacts[i].getFirstName();
        string last = contacts[i].getLastName();
        bool first_contains = (first.find(name) < first.length());
        bool last_contains = (last.find(name) < last.length());
        if (first_contains || last_contains) {
            found_contacts.push_back(contacts[i]);
        }
    }
    return found_contacts;
}

bool PhoneBook::exists(const string& email) const {
    for (int i = 0; i < contacts.size(); i++) {
        if (contacts[i].getEmail() == email) {
            return true;
        }
    }
    return false;
} 
