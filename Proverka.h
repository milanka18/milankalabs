#ifndef PROVERKA_H
#define PROVERKA_H

#include <QString>

class Proverka {
public:
    static bool proverkaName(const QString& name);
    static bool proverkaEmail(const QString& email);
    static QString trimSpace(const QString& str);
    static bool proverkaPhone(const QString& phone);
    static bool proverkaRu(const QString& str);
    static bool proverkaBirthDate(const QString& date);
};

#endif // PROVERKA_H
