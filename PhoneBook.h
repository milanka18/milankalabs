#ifndef PHONEBOOK_H
#define PHONEBOOK_H

#include <QVector>
#include <QString>
#include <QSqlDatabase>
#include "Contact.h"

class PhoneBook {
private:
    QVector<Contact> contacts;
    QSqlDatabase db;//обьект подключения к бд
    bool dbConnected;//флажок подключили ли мы бд

public:
    PhoneBook();
    ~PhoneBook();

    // одключение к бд
    bool connectToDatabase(const QString& host, const QString& dbname,
                           const QString& user, const QString& password);
    void disconnectFromDatabase();
    bool isDatabaseConnected() const { return dbConnected; }//проверяем статус

    // Основные операции
    void addContact(const Contact& contact);//добаляем контакт
    void removeContact(const QString& email);//удаляем по почте
    QVector<Contact> findContacts(const QString& name) const;//ищем контакт по имени
    QVector<Contact> getAllContacts() const { return contacts; }//возвращаем весь массив контактов
    int getCount() const { return contacts.size(); }//кол-во контактов
    bool exists(const QString& email) const;//проверяем существование

    // работа с файлами
    bool saveToFile(const QString& filename) const;//сохраняет в текстовый файл
    bool loadFromFile(const QString& filename);//загружает из файла

    // работа с БД
    bool loadFromDatabase();//сохраняет все контакты из бд
    bool saveToDatabase();//созхраняет все контакты в бд
    bool createTable();//создает таблицу контактов
};

#endif // PHONEBOOK_H
