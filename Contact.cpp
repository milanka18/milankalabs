#include "Contact.h"
#include "Proverka.h"

Contact::Contact() {
}

Contact::Contact(const QString& first, const QString& last, const QString& mail,
                 const QString& phone, const QString& patr,
                 const QString& addr, const QString& birth)
{
    setFirstName(first);
    setLastName(last);
    setEmail(mail);
    setPatronymic(patr);
    setAddress(addr);
    setBirthDate(birth);

    if (!phone.isEmpty()) {
        addPhone(phone);
    }
}

// геттеры

QString Contact::getFirstName() const {
    return firstName;
}

QString Contact::getLastName() const {
    return lastName;
}

QString Contact::getPatronymic() const {
    return patronymic;
}

QString Contact::getAddress() const {
    return address;
}

QString Contact::getBirthDate() const {
    return birthDate;
}

QString Contact::getEmail() const {
    return email;
}

QVector<QString> Contact::getPhones() const {
    return phones;
}

// сеттеры

void Contact::setFirstName(const QString& name) {
    firstName = Proverka::trimSpace(name);
}

void Contact::setLastName(const QString& last) {
    lastName = Proverka::trimSpace(last);
}

void Contact::setPatronymic(const QString& patr) {
    patronymic = Proverka::trimSpace(patr);
}

void Contact::setAddress(const QString& addr) {
    address = Proverka::trimSpace(addr);
}

void Contact::setBirthDate(const QString& birth) {
    birthDate = Proverka::trimSpace(birth);
}

void Contact::setEmail(const QString& mail) {
    email = Proverka::trimSpace(mail);
}

void Contact::setPhones(const QVector<QString>& ph) {
    phones = ph;
}

void Contact::addPhone(const QString& phone) {
    QString trimmed = Proverka::trimSpace(phone);
    if (!trimmed.isEmpty()) {
        phones.push_back(trimmed);
    }
}

// сохранение и загрузка

QString Contact::toString() const {

    QString phoneStr = "";
    for (int i = 0; i < phones.size(); i++) {
        if (i > 0) phoneStr += ", ";
        phoneStr += phones[i];
    }

    return firstName + "|" +
           lastName + "|" +
           patronymic + "|" +
           address + "|" +
           birthDate + "|" +
           email + "|" +
           phoneStr;
}

Contact Contact::fromString(const QString& data) {
    QStringList parts = data.split("|");


    if (parts.size() < 7) {
        return Contact();
    }

    Contact c;

    // заполняем поля в том же порядке, что и в toString()
    c.setFirstName(parts[0]);      // имя
    c.setLastName(parts[1]);       // фамилия
    c.setPatronymic(parts[2]);     // отчество
    c.setAddress(parts[3]);        // адрес
    c.setBirthDate(parts[4]);      // дата рождения
    c.setEmail(parts[5]);          // email

    // елефоны (могут быть через запятую)
    if (!parts[6].isEmpty()) {
        QStringList phoneList = parts[6].split(",");
        for (const QString& phone : phoneList) {
            QString trimmed = phone.trimmed();
            if (!trimmed.isEmpty()) {
                c.addPhone(trimmed);
            }
        }
    }

    return c;
}

// валидация

bool Contact::isValid() const {
    // проверяем обязательные поля
    if (firstName.isEmpty() || lastName.isEmpty() ||
        email.isEmpty() || phones.isEmpty()) {
        return false;
    }


    if (!Proverka::proverkaName(firstName)) return false;//проверяем формат имени
    if (!Proverka::proverkaName(lastName)) return false;//проверяем формат фамилии
    if (!Proverka::proverkaEmail(email)) return false;// проверяем формат почты
    if (!Proverka::proverkaPhone(phones[0])) return false;// проверка формата хотя бы одного телефона

    // проверяем необязательные поля только если они заполнены
    if (!patronymic.isEmpty() && !Proverka::proverkaName(patronymic)) {
        return false;
    }

    if (!birthDate.isEmpty() && !Proverka::proverkaBirthDate(birthDate)) {
        return false;
    }

    return true;
}
