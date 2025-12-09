#pragma once
#include <string>
#include <vector>
using namespace std;
class Contact {
private:
	string firstName;
	string lastName;
	string patronymic;
	string address;
	string birthDate;
	string email;
	vector<string> phones;

public:
	Contact();
	Contact(const string& first, const string& last, const string& mail, const string& phone, const string& patr = "", const string& addr = "", const string& birth = "");
	Contact(const Contact& other);

	string getFirstName() const { return firstName; }
	string getLastName() const { return lastName; }
	string getPatronymic() const { return patronymic; }
	string getAddress() const { return address; }
	string getBirthDate() const { return birthDate; }
	string getEmail() const { return email; }
	vector<string> getPhones() const { return phones; }

	void setFirstName(const string& name) { firstName = name; }
	void setLastName(const string& last) { lastName = last; }
	void setPatronymic(const string& patr) { patronymic = patr; }
	void setAddress(const string& adrr) { address = adrr; }
	void setBirthDate(const string& birth) { birthDate = birth; }
	void setEmail(const string& mail) { email = mail; }
	void setPhones(const vector<string>& ph) { phones = ph; }

	void addPhone(const string& phone) { phones.push_back(phone); }
	string toString() const;
	static Contact fromString(const string& data);
	bool isValid() const;
};

 
