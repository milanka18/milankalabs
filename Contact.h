#ifndef CONTACT_H
#define CONTACT_H

#include <QString>
#include <QVector>

class Contact {
private:
    QString firstName;
    QString lastName;
    QString patronymic;
    QString address;
    QString birthDate;
    QString email;
    QVector<QString> phones;

public:
    Contact();
    Contact(const QString& first, const QString& last, const QString& mail,
            const QString& phone, const QString& patr = "",
            const QString& addr = "", const QString& birth = "");

    // геттеры
    QString getFirstName() const;
    QString getLastName() const;
    QString getPatronymic() const;
    QString getAddress() const;
    QString getBirthDate() const;
    QString getEmail() const;
    QVector<QString> getPhones() const;

    // сеттеры
    void setFirstName(const QString& name);
    void setLastName(const QString& last);
    void setPatronymic(const QString& patr);
    void setAddress(const QString& addr);
    void setBirthDate(const QString& birth);
    void setEmail(const QString& mail);
    void setPhones(const QVector<QString>& ph);
    void addPhone(const QString& phone);

    QString toString() const;
    static Contact fromString(const QString& data);
    bool isValid() const;
};

#endif // CONTACT_H
