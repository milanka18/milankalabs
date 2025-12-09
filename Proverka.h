#pragma once
#include <string>



class Proverka {
public:
	static bool proverkaName(const string& name);
	static bool proverkaEmail(const string& email);
	static string trimSpace(const string& str);
	static bool proverkaPhone(const string& phone);
	static bool proverkaRu(const string& str);
	static bool proverkaBirthDate(const string& date);
}; 
