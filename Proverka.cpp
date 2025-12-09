using namespace std;
#include <cctype>
#include <algorithm>
#include "Proverka.h"

bool Proverka::proverkaName(const string& name) {
    if (name.empty()) {
        return false;
    }
    for (size_t i = 0; i < name.length(); i++) {
        unsigned char c = name[i];
        bool letter = (c >= 192 && c <= 255) || c == 168 || c == 184;
        bool space = (c == ' ');
        bool dash = (c == '-');
        if (!letter && !space && !dash) {
            return false;
        }
    }
    return true;
}

bool Proverka::proverkaRu(const string& str) {
    for (size_t i = 0;i<str.length();i++) {
        unsigned char c = str[i];
        if ((c >= 192 && c <= 255) || c == 168 || c == 184) {
            return true;
        }
    }
    return false;
}

bool Proverka::proverkaEmail(const string& email) {

    if (proverkaRu(email)) {
        return false;
    }

    size_t at_pos = email.find('@');
    if (at_pos >= email.length() || at_pos == 0) {
        return false;
    }

    size_t dot_pos = email.find('.', at_pos + 1);
    if (dot_pos >= email.length() || dot_pos == at_pos + 1) {
        return false;
    }

    size_t last_dot = email.length(); 
    for (size_t i = email.length() - 1; i < email.length(); i--) {
        if (email[i] == '.') {
            last_dot = i;
            break; 
        }
    }
    if (last_dot >= email.length() || last_dot >= email.length() - 2) {
        return false;
    }

    for (size_t i = 0; i < email.length(); i++) {
        char c = email[i];
        bool is_letter_or_digit = (c >= 'a' && c <= 'z') ||
            (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9');
        bool is_special_char = (c == '@' || c == '.' || c == '_' || c == '-' || c == '+');

        if (!is_letter_or_digit && !is_special_char) {
            return false;
        }
    }

    return true;
}

bool Proverka::proverkaPhone(const string& phone) {
    if (phone.empty()) {
        return false;
    }

    string clean_phone;
    for (size_t i = 0;i<phone.length();i++){
        char c = phone[i];
        if (c>='0' && c<='9') {
            clean_phone += c;
        }
    }

    if (clean_phone.length() == 11) {
        return clean_phone[0] == '7' || clean_phone[0] == '8';
    }

    if (clean_phone.length() == 10) {
        return true;
    }

    return false;
}

bool Simvol(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';

}

string Proverka::trimSpace(const string& str) {
    if (str.empty()) {
        return str;
    }
    size_t start = 0;
    while (start < str.length() && Simvol(str[start])) {
        start++;
    }
    size_t end = str.length() - 1;
    while (end > start && Simvol(str[end])) {
        end--;
    }
    if (start > end) {
        return "";
    }
    string result;
    for (size_t i = start; i <= end; i++) {
        result += str[i];
    }
    return result;
}
bool Proverka::proverkaBirthDate(const string& date) {
    if (date.empty()) return true;
    if (date.length() != 10) return false;
    if (date[2] != '.' || date[5] != '.') return false;
    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5) {
            if (date[i] < '0' || date[i] > '9') return false;
        }
    }

    return true;
}
 
