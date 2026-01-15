#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QGroupBox>
#include <QGridLayout>
#include <QComboBox>
#include <QListWidget>
#include "PhoneBook.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);// конструктор
    ~MainWindow();// деструктор

private slots:
    void onAddContact();//добавляем контакт
    void onDeleteContact();//удаляем контакт
    void onSearchContact();//находим контакт
    void onSaveToFile();//сохраняем в файл
    void onLoadFromFile();//загрузить из файла
    void onConnectDB();//подключаемся к бд
    void onSaveToDatabase();//загражаем в бд
    void onLoadFromDatabase();//загразить из бд
    void onEditContact(int row, int column);//радактировать контакт
    void onSortTable();//сортировка таблицы
    void onAddPhone();//добавить телефон
    void onRemovePhone();//удалить телефон

private:
    void setupUI();//создать интерфейс
    void updateTable();//для обновления таблицу контактов
    void clearInputs();//отличить поля ввода
    void fillInputsFromRow(int row);//заполняем поля из строки таблицы
    //поля ввода
    QLineEdit *firstNameEdit;
    QLineEdit *lastNameEdit;
    QLineEdit *patronymicEdit;
    QLineEdit *phoneEdit;
    QLineEdit *emailEdit;
    QLineEdit *addressEdit;
    QLineEdit *birthDateEdit;
    QLineEdit *searchEdit;
    //виджиты
    QListWidget *phoneListWidget;
    QPushButton *addPhoneButton;
    QPushButton *removePhoneButton;

    QComboBox *sortComboBox;//список
    QPushButton *sortButton;//кнопочка сортировки
    //кнопки управления
    QPushButton *addButton;
    QPushButton *updateButton;
    QPushButton *deleteButton;
    QPushButton *searchButton;
    QPushButton *saveFileButton;
    QPushButton *loadFileButton;
    QPushButton *connectDBButton;
    QPushButton *saveDBButton;
    QPushButton *loadDBButton;

    QTableWidget *contactsTable;//таблицв для отображения всех контактов
    PhoneBook phoneBook;//

    bool editMode;//режим редактирования
    QString editingEmail;//почта редактируемого контакта
};

#endif // MAINWINDOW_H
