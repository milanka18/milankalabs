#include "Proverka.h"
#include <QDate>



bool Proverka::proverkaName(const QString& name) {
    if (name.isEmpty()) {
        return false;
    }
    for (int i = 0; i < name.length(); i++) {
        QChar c = name[i];
        // проверка на русские буквы (CP1251), пробел и дефис
        bool letter = c.isLetter();//буква ли это?
        bool space = (c == ' ');//пробел ли это?
        bool dash = (c == '-');
        if (!letter && !space && !dash) {
            return false;
        }
    }
    return true;
}

bool Proverka::proverkaRu(const QString& str) {
    for (int i = 0; i < str.length(); i++) {
        QChar c = str[i];
        if (c.isLetter()) {
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) {
                return true;
            }
        }
    }
    return false;
}
bool Proverka::proverkaEmail(const QString& email) {
        if (proverkaRu(email)) {
            return false;
        }

        // ищем символ @ через цикл
        int at_pos = -1;
        for (int i = 0; i < email.length(); i++) {
            if (email[i] == '@') {
                at_pos = i;
                break;
            }
        }

        // @ должна быть в строке и не в начале
        if (at_pos == -1 || at_pos == 0) {
            return false;
        }

        // Ищем точку после @
        int dot_pos = -1;
        for (int i = at_pos + 1; i < email.length(); i++) {
            if (email[i] == '.') {
                dot_pos = i;
                break;
            }
        }

        // Точка должна быть найдена
        if (dot_pos == -1) {
            return false;
        }

        // Точка не может идти сразу после @ (например user@.com)
        if (dot_pos == at_pos + 1) {
            return false;
        }

        // Точка не может быть последним символом
        if (dot_pos == email.length() - 1) {
            return false;
        }

        // Проверка допустимых символов
        for (int i = 0; i < email.length(); i++) {
            QChar c = email[i];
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


bool Proverka::proverkaPhone(const QString& phone) {
    if (phone.isEmpty()) {
        return false;
    }

    QString clean_phone;
    for (int i = 0; i < phone.length(); i++) {
        QChar c = phone[i];
        if (c >= '0' && c <= '9') {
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

// вспомогательная функция для trimSpace
bool Simvol(QChar c) {
    return c == ' '||  c == '\t' || c == '\n' ||  c == '\r' ||  c == '\v' || c == '\f';
}

QString Proverka::trimSpace(const QString& str) {//для удаления пробелов,табуляции, переводы строки
    //с начала и конца строки
    if (str.isEmpty()) {
        return str;
    }
    int start = 0;
    while (start < str.length() && Simvol(str[start])) {
        start++;//ищем пробелы, как только находим непробеленую букву останавливаемся
    }
    int end = str.length() - 1;
    while (end > start && Simvol(str[end])) {
        end--;//также но наоборот
    }
    if (start > end) {
        return ""; // Строка состояла только из пробелов
    }

    // Исправлена логика сборки строки
    return str.mid(start, end - start + 1);//извлекаем часть строки из любого места
}

bool Proverka::proverkaBirthDate(const QString& date) {
    if (date.isEmpty()) return true;
    if (date.length() != 10) return false;
    if (date[2] != '.' || date[5] != '.') return false;
    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5) {
            if (date[i] < '0' || date[i] > '9') return false;
        }
    }
    // Извлекаем день, месяц, год
    int day = date.mid(0, 2).toInt();
    int month = date.mid(3, 2).toInt();
    int year = date.mid(6, 4).toInt();

    // Проверка диапазонов
    if (month < 1 || month > 12) {
        return false;
    }

    if (day < 1 || day > 31) {
        return false;
    }

    // Используем QDate для проверки корректности даты (учитывает високосные годы и количество дней в месяце)
    QDate birthDate(year, month, day);
    if (!birthDate.isValid()) {
        return false;
    }

    // Проверка: дата рождения должна быть меньше текущей даты
    QDate currentDate = QDate::currentDate();
    if (birthDate >= currentDate) {
        return false;
    }

    return true;
}

