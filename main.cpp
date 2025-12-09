
#include <iostream>
#include <fstream>
#include <locale>
#include <clocale>
#ifdef _WIN32
#include "windows.h"
#endif
#include "Contact.h"
#include "Proverka.h"
#include "PhoneBook.h"

void setupRussian() {
#ifdef _WIN32
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
#else
    setlocale(LC_ALL, "ru_RU.UTF-8");
#endif
}

void showMenu() {
    cout << "\n=== ТЕЛЕФОННАЯ КНИГА ===" << endl;
    cout << "1. Добавить контакт" << endl;
    cout << "2. Показать все контакты" << endl;
    cout << "3. Найти контакт" << endl;
    cout << "4. Удалить контакт" << endl;
    cout << "5. Выйти" << endl;
    cout << "Выберите действие: ";
}

void showContact(const Contact& contact) {
    cout << "\n--- КОНТАКТ ---" << endl;
    cout << "Имя: " << contact.getFirstName() << endl;
    cout << "Фамилия: " << contact.getLastName() << endl;

    cout << "Отчество: " <<
        (contact.getPatronymic().empty() ? "не указано" : contact.getPatronymic()) << endl;

    cout << "Адрес: " <<
        (contact.getAddress().empty() ? "не указан" : contact.getAddress()) << endl;

    cout << "Дата рождения: " <<
        (contact.getBirthDate().empty() ? "не указана" : contact.getBirthDate()) << endl;

    cout << "Email: " << contact.getEmail() << endl;

    auto phones = contact.getPhones();
    cout << "Телефоны: ";
    for (size_t i = 0; i < phones.size(); i++) {
        if (i > 0) cout << ", ";
        cout << phones[i];
    }
    cout << endl;
}

void saveToFile(const PhoneBook& book) {
    ofstream file("contacts.txt");
    if (file.is_open()) {
        auto contacts = book.getAllContacts();
        for (size_t i = 0; i < contacts.size(); i++) {
            file << contacts[i].toString() << endl;
        }
        file.close();
        cout << "Контакты сохранены!" << endl;
    }
    else {
        cout << "Ошибка сохранения!" << endl;
    }
}

void loadFromFile(PhoneBook& book) {
    ifstream file("contacts.txt");
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            if (!line.empty()) {
                Contact contact = Contact::fromString(line);
                book.addContact(contact);
            }
        }
        file.close();
        cout << "Контакты загружены!" << endl;
    }
}

int main() {
    setupRussian();
    PhoneBook book;

    loadFromFile(book);

    int choice;
    do {
        showMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: {
            string first, last, email, address, birthDate, phone, patronymic;

            cout << "Введите имя: ";
            getline(cin, first);
            first = Proverka::trimSpace(first);

            cout << "Введите фамилию: ";
            getline(cin, last);
            last = Proverka::trimSpace(last);

            cout << "Введите email: ";
            getline(cin, email);
            email = Proverka::trimSpace(email);

            cout << "Введите телефон: ";
            getline(cin, phone);
            phone = Proverka::trimSpace(phone);

            cout << "Введите отчество (если есть): ";
            getline(cin, patronymic);
            patronymic = Proverka::trimSpace(patronymic);

            cout << "Введите адрес (если есть): ";
            getline(std::cin, address);
            address = Proverka::trimSpace(address);

            cout << "Введите дату рождения : ";
            getline(std::cin, birthDate);
            birthDate = Proverka::trimSpace(birthDate);
 
            if (first.empty() || last.empty() || email.empty() || phone.empty()) {
                cout << "Ошибка! Все поля обязательны!" << endl;
                break;
            }

            if (!Proverka::proverkaName(first)) {
                cout << "Ошибка! Имя содержит недопустимые символы!" << endl;
                break;
            }

            if (!Proverka::proverkaName(last)) {
                cout << "Ошибка! Фамилия содержит недопустимые символы!" << endl;
                break;
            }

            if (!Proverka::proverkaEmail(email)) {
                cout << "Ошибка! Неверный формат email! Email должен содержать @, точку после @ и не содержать русских букв." << endl;
                break;
            }

            if (!Proverka::proverkaPhone(phone)) {
                cout << "Ошибка! Неверный формат телефона! Должен начинаться с 8, +7 или содержать 10 цифр." << endl;
                break;
            }

            if (book.exists(email)) {
                cout << "Ошибка! Контакт с таким email уже существует!" << endl;
                break;
            }
            if (!birthDate.empty() && !Proverka::proverkaBirthDate(birthDate)) {
                cout << "Ошибка! Неверный формат даты!" << endl;
                break;
            }

            Contact contact;
            contact.setFirstName(first);
            contact.setLastName(last);
            contact.setEmail(email);
            contact.addPhone(phone);
            if (!patronymic.empty()) contact.setPatronymic(patronymic);
            if (!address.empty()) contact.setAddress(address);
            if (!birthDate.empty()) contact.setBirthDate(birthDate);
          
            book.addContact(contact);
            cout << "Контакт добавлен!" << endl;
            break;
        }

        case 2: {
            auto contacts = book.getAllContacts();
            if (contacts.empty()) {
                cout << "Телефонная книга пуста!" << endl;
            }
            else {
                cout << "\nВсего контактов: " << contacts.size() << endl;
                for (size_t i = 0; i < contacts.size(); i++) {
                    showContact(contacts[i]);
                }
            }
            break;
        }

        case 3: {
            string name;
            cout << "Введите имя или фамилию для поиска: ";
            getline(cin, name);

            auto found = book.findContacts(name);
            if (found.empty()) {
                cout << "Контакты не найдены!" << endl;
            }
            else {
                cout << "\nНайдено контактов: " << found.size() << endl;
                for (size_t i = 0; i < found.size(); i++) {
                    showContact(found[i]);
                }
            }
            break;
        }

        case 4: {
            string email;
            cout << "Введите email контакта для удаления: ";
            getline(cin, email);

            if (book.exists(email)) {
                book.removeContact(email);
                cout << "Контакт удален!" << endl;
            }
            else {
                cout << "Контакт не найден!" << endl;
            }
            break;
        }

        case 5:
            saveToFile(book);
            cout << "До свидания!" << endl;
            break;

        default:
            cout << "Неверный выбор!" << endl;
        }
    } while (choice != 5);

    return 0;
} 
