#include "PhoneBook.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QSqlQuery>//выполнение sql запросов к базе данных(SELECT DELETE)
#include <QSqlError>//обработка sql запросов

PhoneBook::PhoneBook() : dbConnected(false) {
}

PhoneBook::~PhoneBook() {
    if (dbConnected) {
        db.close();
    }
}

// подключение к бд

bool PhoneBook::connectToDatabase(const QString& host, const QString& dbname,
                                  const QString& user, const QString& password) {
    db = QSqlDatabase::addDatabase("QPSQL");//создание объекта соединения с бд
    db.setHostName(host);//адрес сервера бд
    db.setDatabaseName(dbname);//имя бд
    db.setUserName(user);//имя пользователя
    db.setPassword(password);//пароль
    db.setPort(5432);//порт postgresql

    if (!db.open()) {
        qDebug() << "Ошибка подключения к БД:" << db.lastError().text();//получаем объект с информацией об ошибке и выводим
        dbConnected = false;
        return false;
    }

    qDebug() << "Успешно подключено к PostgreSQL!";
    dbConnected = true;

    // создаём таблицу если её нет
    createTable();

    return true;
}

void PhoneBook::disconnectFromDatabase() {
    if (dbConnected) {
        db.close();
        dbConnected = false;
    }
}

// ============ СОЗДАНИЕ ТАБЛИЦЫ ============

bool PhoneBook::createTable() {
    if (!dbConnected) return false;

    QSqlQuery query(db);
    QString createSQL =
        "CREATE TABLE IF NOT EXISTS contacts ("
        "id SERIAL PRIMARY KEY, "
        "first_name VARCHAR(100) NOT NULL, "
        "last_name VARCHAR(100) NOT NULL, "
        "patronymic VARCHAR(100), "
        "phone VARCHAR(20) NOT NULL, "
        "email VARCHAR(100) UNIQUE NOT NULL, "
        "address TEXT, "
        "birth_date VARCHAR(20)"
        ")";

    if (!query.exec(createSQL)) {
        qDebug() << "Ошибка создания таблицы:" << query.lastError().text();
        return false;
    }

    qDebug() << "Таблица contacts готова!";
    return true;
}

// загрузка из бд

bool PhoneBook::loadFromDatabase() {
    if (!dbConnected) return false;

    contacts.clear();
//выбираем  из таблицы контактов все строки и просим вернутт эти 7 столбцов
    QSqlQuery query("SELECT first_name, last_name, patronymic, phone, email, address, birth_date FROM contacts", db);

    while (query.next()) {
        QString firstName = query.value(0).toString();
        QString lastName = query.value(1).toString();
        QString patronymic = query.value(2).toString();
        QString phone = query.value(3).toString();
        QString email = query.value(4).toString();
        QString address = query.value(5).toString();
        QString birthDate = query.value(6).toString();

        Contact contact(firstName, lastName, email, phone, patronymic, address, birthDate);
        contacts.push_back(contact);
    }

    qDebug() << "Загружено контактов из БД:" << contacts.size();
    return true;
}

// ============ СОХРАНЕНИЕ В БД ============

bool PhoneBook::saveToDatabase() {
    if (!dbConnected) return false;

    // Очищаем таблицу
    QSqlQuery clearQuery(db);
    if (!clearQuery.exec("DELETE FROM contacts")) {//
        qDebug() << "Ошибка очистки таблицы:" << clearQuery.lastError().text();
        return false;
    }

    // Вставляем все контакты
    QSqlQuery query(db);
    query.prepare("INSERT INTO contacts (first_name, last_name, patronymic, phone, email, address, birth_date) "
                  "VALUES (:first, :last, :patronymic, :phone, :email, :address, :birth)");

    for (int i = 0; i < contacts.size(); i++) {
        query.bindValue(":first", contacts[i].getFirstName());
        query.bindValue(":last", contacts[i].getLastName());
        query.bindValue(":patronymic", contacts[i].getPatronymic());
        QString phone = contacts[i].getPhones().isEmpty() ? "" : contacts[i].getPhones()[0];
        query.bindValue(":phone", phone);
        query.bindValue(":email", contacts[i].getEmail());
        query.bindValue(":address", contacts[i].getAddress());
        query.bindValue(":birth", contacts[i].getBirthDate());

        if (!query.exec()) {
            qDebug() << "Ошибка вставки контакта:" << query.lastError().text();
            return false;
        }
    }

    qDebug() << "Сохранено контактов в БД:" << contacts.size();
    return true;
}

//добавляем контакт

void PhoneBook::addContact(const Contact& contact) {
    contacts.push_back(contact);

    // если подключена БД - сразу добавляем в неё
    if (dbConnected) {
        QSqlQuery query(db);
        query.prepare("INSERT INTO contacts (first_name, last_name, patronymic, phone, email, address, birth_date) "
                      "VALUES (:first, :last, :patronymic, :phone, :email, :address, :birth)");
//отпаврляем мнокпатный запрос,с пустыми местами, чтобы потом заполнить значениями
        query.bindValue(":first", contact.getFirstName());
        query.bindValue(":last", contact.getLastName());
        query.bindValue(":patronymic", contact.getPatronymic());
        QString phone = contact.getPhones().isEmpty() ? "" : contact.getPhones()[0];
        query.bindValue(":phone", phone);
        query.bindValue(":email", contact.getEmail());
        query.bindValue(":address", contact.getAddress());
        query.bindValue(":birth", contact.getBirthDate());//привязываем значения

        if (!query.exec()) {
            qDebug() << "Ошибка добавления в БД:" << query.lastError().text();
        }
    }
}

// удаляем контакт

void PhoneBook::removeContact(const QString& email) {
    for (int i = 0; i < contacts.size(); i++) {
        if (contacts[i].getEmail() == email) {
            contacts.remove(i);

            // удаляем из БД
            if (dbConnected) {
                QSqlQuery query(db);
                query.prepare("DELETE FROM contacts WHERE email = :email");
                query.bindValue(":email", email);

                if (!query.exec()) {
                    qDebug() << "Ошибка удаления из БД:" << query.lastError().text();
                }
            }
            break;
        }
    }
}

// поиск кантактов

QVector<Contact> PhoneBook::findContacts(const QString& name) const {
    QVector<Contact> found;
    for (int i = 0; i < contacts.size(); i++) {
        QString first = contacts[i].getFirstName();
        QString last = contacts[i].getLastName();
        if (first.contains(name, Qt::CaseInsensitive) ||
            last.contains(name, Qt::CaseInsensitive)) {
            found.push_back(contacts[i]);//ищем подстроку в строке(игнорируем регистр букв) содержит ли строка name в
            //или в фамилии
        }
    }
    return found;
}

// ============ ПРОВЕРКА СУЩЕСТВОВАНИЯ ============

bool PhoneBook::exists(const QString& email) const {
    for (int i = 0; i < contacts.size(); i++) {
        if (contacts[i].getEmail() == email) {
            return true;
        }
    }
    return false;
}

// работв с файлами

bool PhoneBook::saveToFile(const QString& filename) const {
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {//открываем файл для записи в тестовом режиме
        qDebug() << "Не удалось открыть файл для записи:" << filename;
        return false;
    }

    QTextStream out(&file);//создаем поток для удобной работы с файлами от программы к файлу
    for (int i = 0; i < contacts.size(); i++) {
        out << contacts[i].toString() << "\n";
    }

    file.close();
    qDebug() << "Сохранено контактов в файл:" << contacts.size();
    return true;
}

bool PhoneBook::loadFromFile(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {// открываем файл для чтения
        qDebug() << "Не удалось открыть файл для чтения:" << filename;
        return false;
    }

    QTextStream in(&file);
    contacts.clear();//чтобы не было дубликатов

    int loaded = 0;//счетчик успешно загруженных контактов
    int skipped = 0;//счетчик пропущенных строк

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();//удаляем пробелы
        if (!line.isEmpty()) {
            Contact contact = Contact::fromString(line);//разбират по символу строку


            if (!contact.getFirstName().isEmpty() &&
                !contact.getLastName().isEmpty() &&
                !contact.getEmail().isEmpty() &&
                !contact.getPhones().isEmpty()) {//проверка, что обязательные поля заполнены

                contacts.push_back(contact);//добавляем в конец
                loaded++;
                qDebug() << " Загружен контакт:" << contact.getFirstName() << contact.getLastName();
            } else {
                skipped++;
                qDebug() << " Пропущена строка (не хватает полей):" << line;
            }
        }
    }

    file.close();
    qDebug() << "=== ИТОГО: Загружено:" << loaded << "| Пропущено:" << skipped << "===";
    return true;//сколько контактов успешно загружено
}
