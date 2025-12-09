#include "Contact.h"
using namespace std;
#include <sstream>



Contact::Contact() {}

Contact::Contact(const string& first, const string& last, const string& mail, const string& phone, const string& patr , const string& addr , const string& birth ){
    firstName = first;
    lastName = last;
    email = mail;
    phones.push_back(phone);
}


string Contact::toString() const {
    string result = firstName + "|" + lastName + "|" + patronymic + "|" +
        address + "|" + birthDate + "|" + email + "|";

    for (size_t i = 0; i < phones.size(); i++) {
        if (i > 0) result += ";";
        result += phones[i];
    }
    return result;
}
    
Contact Contact::fromString(const string& data) {
    Contact contact;
    istringstream stream(data);
    string part;
    vector<string> parts;

    while (getline(stream, part, '|')) { parts.push_back(part); }
    if (parts.size() >= 6) {
        contact.firstName = parts[0];
        contact.lastName = parts[1];
        contact.patronymic = parts[2];
        contact.address = parts[3];
        contact.birthDate = parts[4];
        contact.email = parts[5];
        if (parts.size() > 6 && !parts[6].empty()) {
            istringstream phoneStream(parts[6]);
            string phone;
            while (getline(phoneStream, phone, ';')) {
                contact.phones.push_back(phone);
            }
        }
    }

    return contact;
}

bool Contact::isValid() const { return !firstName.empty() && !lastName.empty() && !email.empty() && !phones.empty(); }

 
