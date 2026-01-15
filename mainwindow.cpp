#include "mainwindow.h"
#include "Proverka.h"
#include <QFileDialog>
#include <QHeaderView>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    editMode = false;
    setupUI();
    setWindowTitle("Телефонная книга");
    resize(900, 650);
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()//создает все виджеты
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);//создаем главный виджет

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);//

    // Форма ввода
    QGridLayout *grid = new QGridLayout();//создаем таблицу

    grid->addWidget(new QLabel("Имя:"), 0, 0);//добавляем элементы в ячейки по типу строка и столбец
    firstNameEdit = new QLineEdit();
    grid->addWidget(firstNameEdit, 0, 1);

    grid->addWidget(new QLabel("Фамилия:"), 0, 2);
    lastNameEdit = new QLineEdit();
    grid->addWidget(lastNameEdit, 0, 3);

    grid->addWidget(new QLabel("Отчество:"), 1, 0);
    patronymicEdit = new QLineEdit();
    grid->addWidget(patronymicEdit, 1, 1);

    grid->addWidget(new QLabel("Email:"), 1, 2);
    emailEdit = new QLineEdit();
    grid->addWidget(emailEdit, 1, 3);

    grid->addWidget(new QLabel("Адрес:"), 2, 0);
    addressEdit = new QLineEdit();
    grid->addWidget(addressEdit, 2, 1);

    grid->addWidget(new QLabel("Дата рождения:"), 2, 2);
    birthDateEdit = new QLineEdit();
    grid->addWidget(birthDateEdit, 2, 3);

    mainLayout->addLayout(grid);//добавляем сетку в главный layout

    // Телефоны
    QHBoxLayout *phoneLine = new QHBoxLayout();//создаем виджет с телефоном
    phoneLine->addWidget(new QLabel("Телефон:"));// добавляем в главный layout
    phoneEdit = new QLineEdit();//создаем виджет для вводлм
    phoneLine->addWidget(phoneEdit);
    addPhoneButton = new QPushButton("Добавить");
    phoneLine->addWidget(addPhoneButton);//создаем и добавляем клопку добавить
    removePhoneButton = new QPushButton("Удалить");
    phoneLine->addWidget(removePhoneButton);
    mainLayout->addLayout(phoneLine);

    phoneListWidget = new QListWidget();//создаем список телефонов
    phoneListWidget->setMaximumHeight(60);//ограничиваем по высоте, чтобы не был большой
    mainLayout->addWidget(phoneListWidget);//и добавляем в главный layout

    // Кнопки
    QHBoxLayout *buttons = new QHBoxLayout();//
    addButton = new QPushButton("Добавить");
    buttons->addWidget(addButton);
    updateButton = new QPushButton("Обновить");
    updateButton->setVisible(false);
    buttons->addWidget(updateButton);
    deleteButton = new QPushButton("Удалить");
    buttons->addWidget(deleteButton);
    mainLayout->addLayout(buttons);

    // Поиск и сортировка
    QHBoxLayout *search = new QHBoxLayout();//создаем кнопки для поиска и добавляем
    search->addWidget(new QLabel("Поиск:"));
    searchEdit = new QLineEdit();
    search->addWidget(searchEdit);
    searchButton = new QPushButton("Найти");
    search->addWidget(searchButton);

    search->addWidget(new QLabel("Сортировка:"));//создаем для сортировки
    sortComboBox = new QComboBox();
    sortComboBox->addItem("Имя");
    sortComboBox->addItem("Фамилия");
    sortComboBox->addItem("Email");
    sortComboBox->addItem("Дата рождения");
    search->addWidget(sortComboBox);
    sortButton = new QPushButton("Сортировать");
    search->addWidget(sortButton);
    mainLayout->addLayout(search);

    // Таблица
    contactsTable = new QTableWidget();
    contactsTable->setColumnCount(7);
    contactsTable->setHorizontalHeaderLabels({"Имя", "Фамилия", "Отчество", "Телефоны", "Email", "Адрес", "Дата"});
    contactsTable->setSelectionBehavior(QAbstractItemView::SelectRows);//выделяет всю строку для удобства редактирования( таблица контакотов, установи поведение выделения:выделить строку)
    contactsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    mainLayout->addWidget(contactsTable);

    // кнопки файлов и БД
    QHBoxLayout *files = new QHBoxLayout();
    saveFileButton = new QPushButton("Сохранить файл");
    files->addWidget(saveFileButton);
    loadFileButton = new QPushButton("Загрузить файл");
    files->addWidget(loadFileButton);
    connectDBButton = new QPushButton("Подключить БД");
    files->addWidget(connectDBButton);
    saveDBButton = new QPushButton("Сохранить БД");
    saveDBButton->setEnabled(false);
    files->addWidget(saveDBButton);
    loadDBButton = new QPushButton("Загрузить БД");
    loadDBButton->setEnabled(false);
    files->addWidget(loadDBButton);
    mainLayout->addLayout(files);

    // одключаем сигналы для кнопок
    connect(addButton, &QPushButton::clicked, this, &MainWindow::onAddContact);
    connect(updateButton, &QPushButton::clicked, this, &MainWindow::onAddContact);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteContact);
    connect(searchButton, &QPushButton::clicked, this, &MainWindow::onSearchContact);
    connect(sortButton, &QPushButton::clicked, this, &MainWindow::onSortTable);
    connect(saveFileButton, &QPushButton::clicked, this, &MainWindow::onSaveToFile);
    connect(loadFileButton, &QPushButton::clicked, this, &MainWindow::onLoadFromFile);
    connect(connectDBButton, &QPushButton::clicked, this, &MainWindow::onConnectDB);
    connect(saveDBButton, &QPushButton::clicked, this, &MainWindow::onSaveToDatabase);
    connect(loadDBButton, &QPushButton::clicked, this, &MainWindow::onLoadFromDatabase);
    connect(contactsTable, &QTableWidget::cellDoubleClicked, this, &MainWindow::onEditContact);
    connect(addPhoneButton, &QPushButton::clicked, this, &MainWindow::onAddPhone);
    connect(removePhoneButton, &QPushButton::clicked, this, &MainWindow::onRemovePhone);
}

void MainWindow::onAddPhone()
{
    QString phone = phoneEdit->text().trimmed();

    if (phone.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите номер телефона!");
        return;
    }

    if (!Proverka::proverkaPhone(phone)) {
        QMessageBox::warning(this, "Ошибка", "Неверный формат телефона!");
        return;
    }

    phoneListWidget->addItem(phone);
    phoneEdit->clear();
}

void MainWindow::onRemovePhone()
{
    int row = phoneListWidget->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Ошибка", "Выберите телефон для удаления!");
        return;
    }

    delete phoneListWidget->takeItem(row);//извлекает элемент из списка
}

void MainWindow::onAddContact()
{

    QString firstName = firstNameEdit->text().trimmed();//получаем текст из полля и удаляем пробелы
    QString lastName = lastNameEdit->text().trimmed();
    QString patronymic = patronymicEdit->text().trimmed();
    QString email = emailEdit->text().trimmed();
    QString address = addressEdit->text().trimmed();
    QString birthDate = birthDateEdit->text().trimmed();

    // проверка обязательных полей
    if (firstName.isEmpty() || lastName.isEmpty() || email.isEmpty()) {
        QMessageBox::warning(this, "Ошибка",
                             "Заполните обязательные поля:\n"
                             "- Имя\n"
                             "- Фамилия\n"
                             "- Email");
        return;
    }

    if (phoneListWidget->count() == 0) {
        QMessageBox::warning(this, "Ошибка",
                             "Добавьте хотя бы один телефон!");
        return;
    }

    // ============ ШАГ 3: СОБИРАЕМ ТЕЛЕФОНЫ ИЗ СПИСКА ============
    QVector<QString> phones;
    for (int i = 0; i < phoneListWidget->count(); i++) {
        phones.append(phoneListWidget->item(i)->text());
    }

    // валидация каждого поля

    // проверка имени
    if (!Proverka::proverkaName(firstName)) {
        QMessageBox::warning(this, "Ошибка валидации",
                             "Неверный формат ИМЕНИ!\n\n"
                             "Требования:\n"
                             "✓ Только буквы, пробелы и дефис\n"
                             "✓ Должно начинаться с буквы\n"
                             "✓ Не должно начинаться или заканчиваться дефисом\n\n"
                             "Ваш ввод: " + firstName);
        return;
    }

    // проверка фамилии
    if (!Proverka::proverkaName(lastName)) {
        QMessageBox::warning(this, "Ошибка валидации",
                             "Неверный формат ФАМИЛИИ!\n\n"
                             "Требования:\n"
                             "✓ Только буквы, пробелы и дефис\n"
                             "✓ Должна начинаться с буквы\n"
                             "✓ Не должна начинаться или заканчиваться дефисом\n\n"
                             "Ваш ввод: " + lastName);
        return;
    }

    // проверка отчества  (только если заполнено)
    if (!patronymic.isEmpty() && !Proverka::proverkaName(patronymic)) {
        QMessageBox::warning(this, "Ошибка валидации",
                             "Неверный формат ОТЧЕСТВА!\n\n"
                             "Требования:\n"
                             "✓ Только буквы, пробелы и дефис\n"
                             "✓ Должно начинаться с буквы\n"
                             "✓ Не должно начинаться или заканчиваться дефисом\n\n"
                             "Ваш ввод: " + patronymic);
        return;
    }

    // проверка почты
    if (!Proverka::proverkaEmail(email)) {
        QMessageBox::warning(this, "Ошибка валидации",
                             "Неверный формат EMAIL!\n\n"
                             "Требования:\n"
                             "✓ Должен содержать символ @\n"
                             "✓ Должен быть домен (например: user@mail.ru)\n"
                             "✓ Только латинские буквы, цифры и символы ._-+\n"
                             "✓ Без пробелов (даже вокруг @)\n\n"
                             "Ваш ввод: " + email);
        return;
    }

    // проверка телефонов
    for (int i = 0; i < phones.size(); i++) {
        if (!Proverka::proverkaPhone(phones[i])) {
            QMessageBox::warning(this, "Ошибка валидации",
                                 QString("Неверный формат ТЕЛЕФОНА № %1\n\n"
                                         "Допустимые форматы:\n"
                                         "✓ +78121234567\n"
                                         "✓ 88121234567\n"
                                         "✓ +7(812)1234567\n"
                                         "✓ 8(812)1234567\n"
                                         "✓ +7(812)123-45-67\n"
                                         "✓ 8(812)123-45-67\n\n"
                                         "Ваш ввод: %2")
                                     .arg(i + 1)
                                     .arg(phones[i]));
            return;
        }
    }

    // проверка даты рождения (только если заполнена)
    if (!birthDate.isEmpty() && !Proverka::proverkaBirthDate(birthDate)) {
        QMessageBox::warning(this, "Ошибка валидации",
                             "Неверный формат ДАТЫ РОЖДЕНИЯ!\n\n"
                             "Требования:\n"
                             "✓ Формат: ДД.ММ.ГГГГ (например, 01.01.1990)\n"
                             "✓ Дата должна быть меньше текущей\n"
                             "✓ Месяц от 1 до 12\n"
                             "✓ День от 1 до 31 (с учётом месяца)\n"
                             "✓ Учитываются високосные года\n\n"
                             "Ваш ввод: " + birthDate);
        return;
    }

    // создаем контакт
    Contact contact(firstName, lastName, email, phones[0],
                    patronymic, address, birthDate);

    // Добавляем остальные телефоны (если есть)
    for (int i = 1; i < phones.size(); i++) {
        contact.addPhone(phones[i]);
    }

    // режим редактирования и добавления
    if (editMode) {
        // Проверка уникальности email при редактировании
        if (editingEmail != email && phoneBook.exists(email)) {
            QMessageBox::warning(this, "Ошибка",
                                 "Email уже используется другим контактом!");
            return;
        }

        phoneBook.removeContact(editingEmail);//удаляеем старый
        phoneBook.addContact(contact);//добавляем новый
        updateTable();
        clearInputs();//обновлем интерфейс
        editMode = false;//выходим из режима редактирования
        addButton->setVisible(true);//показывааем кнопку добаавить
        updateButton->setVisible(false);//скрываем кнопку обновить
        QMessageBox::information(this, "Успех", " Контакт успешно обновлён!");

    } else {
        // Проверка уникальности email при добавлении
        if (phoneBook.exists(email)) {
            QMessageBox::warning(this, "Ошибка",
                                 "Контакт с таким email уже существует!");
            return;
        }

        phoneBook.addContact(contact);
        updateTable();
        clearInputs();
        QMessageBox::information(this, "Успех", " Контакт успешно добавлен!");
    }
}


void MainWindow::onDeleteContact()
{
    int row = contactsTable->currentRow();//получаем номер строки
    if (row < 0) {
        QMessageBox::warning(this, "Ошибка", "Выберите контакт!");
        return;
    }

    QString email = contactsTable->item(row, 4)->text();//удаляем по почте контак
    //т.к она уникальная

    int reply = QMessageBox::question(this, "Подтверждение", "Удалить контакт?",
                                      QMessageBox::Yes | QMessageBox::No);//вылезает окно хотим ли мы удалить

    if (reply == QMessageBox::Yes) {
        phoneBook.removeContact(email);
        updateTable();
        clearInputs();

        if (editMode && editingEmail == email) {//если редактируем и удаляем тот же контакт, то сбрасыываем режим редактирования
            editMode = false;//выходим из режима редактирования
            addButton->setVisible(true);//показываем кнопку добавить
            updateButton->setVisible(false);//скрываем кнопку обновить
        }

        QMessageBox::information(this, "Успех", "Контакт удалён!");
    }
}

void MainWindow::onSearchContact()
{
    QString text = searchEdit->text().trimmed();
    if (text.isEmpty()) {
        updateTable();
        return;
    }//покаазываем все контакты из базы без фильтров

    QVector<Contact> found = phoneBook.findContacts(text);

    if (found.isEmpty()) {
        QMessageBox::information(this, "Результат", "Ничего не найдено!");
        return;
    }

    contactsTable->setRowCount(found.size());//создаем ровно столько строк, сколько нашли контактов
    for (int i = 0; i < found.size(); i++) {
        contactsTable->setItem(i, 0, new QTableWidgetItem(found[i].getFirstName()));//в таблице, с строке сномером i, в первом столбце
        //поместим новую ячейку с текстом, который равен имени i-го найденного элемента
        contactsTable->setItem(i, 1, new QTableWidgetItem(found[i].getLastName()));
        contactsTable->setItem(i, 2, new QTableWidgetItem(found[i].getPatronymic()));
        contactsTable->setItem(i, 3, new QTableWidgetItem(found[i].getPhones().join(", ")));
        contactsTable->setItem(i, 4, new QTableWidgetItem(found[i].getEmail()));
        contactsTable->setItem(i, 5, new QTableWidgetItem(found[i].getAddress()));
        contactsTable->setItem(i, 6, new QTableWidgetItem(found[i].getBirthDate()));
    }
}

void MainWindow::onSortTable()
{
    QString sortBy = sortComboBox->currentText();//узнаем по чему сортируем
    QVector<Contact> contacts = phoneBook.getAllContacts();//получаем все контакты
//сортируем
    if (sortBy == "Имя") {
        std::sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
            return a.getFirstName() < b.getFirstName();
        });
    } else if (sortBy == "Фамилия") {
        std::sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
            return a.getLastName() < b.getLastName();
        });
    } else if (sortBy == "Email") {
        std::sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
            return a.getEmail() < b.getEmail();
        });
    } else if (sortBy == "Дата рождения") {
        std::sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
            return a.getBirthDate() < b.getBirthDate();
        });
    }

    contactsTable->setRowCount(contacts.size());//очищам таблицу и устанавливаем кол-во строк
    for (int i = 0; i < contacts.size(); i++) {
        contactsTable->setItem(i, 0, new QTableWidgetItem(contacts[i].getFirstName()));//заполняем
        //для каждого контакта создай строку в таблице и заполни все столбцы (Имя, Фамилия, Телефоны, Email и т.д.)"
        contactsTable->setItem(i, 1, new QTableWidgetItem(contacts[i].getLastName()));
        contactsTable->setItem(i, 2, new QTableWidgetItem(contacts[i].getPatronymic()));
        contactsTable->setItem(i, 3, new QTableWidgetItem(contacts[i].getPhones().join(", ")));
        contactsTable->setItem(i, 4, new QTableWidgetItem(contacts[i].getEmail()));
        contactsTable->setItem(i, 5, new QTableWidgetItem(contacts[i].getAddress()));
        contactsTable->setItem(i, 6, new QTableWidgetItem(contacts[i].getBirthDate()));
    }
}

void MainWindow::onEditContact(int row, int column)
{
    Q_UNUSED(column);
    fillInputsFromRow(row);
    editMode = true;
    editingEmail = contactsTable->item(row, 4)->text();
    addButton->setVisible(false);
    updateButton->setVisible(true);
}
//сохраняем в файл
void MainWindow::onSaveToFile()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить", "", "*.txt");
    if (fileName.isEmpty()) return;

    if (phoneBook.saveToFile(fileName)) {
        QMessageBox::information(this, "Успех", "Сохранено!");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить!");
    }
}
//загружаем из файла
void MainWindow::onLoadFromFile()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Открыть", "", "*.txt");
    if (fileName.isEmpty()) return;

    if (phoneBook.loadFromFile(fileName)) {
        updateTable();
        QMessageBox::information(this, "Успех", "Загружено!");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось загрузить!");
    }
}

void MainWindow::onConnectDB()
{
    QDialog dialog(this);//создаем всплывающее окно для бд
    dialog.setWindowTitle("Подключение к БД");

    QFormLayout form(&dialog);
//создаем поля
    QLineEdit *hostEdit = new QLineEdit("localhost");
    form.addRow("Хост:", hostEdit);

    QLineEdit *dbEdit = new QLineEdit("phonebook_db");
    form.addRow("База:", dbEdit);

    QLineEdit *userEdit = new QLineEdit("postgres");
    form.addRow("Пользователь:", userEdit);

    QLineEdit *passEdit = new QLineEdit("postgres");
    passEdit->setEchoMode(QLineEdit::Password);
    form.addRow("Пароль:", passEdit);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttonBox);//создаем поля ок и cancel

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);//подключаем сигналы

    if (dialog.exec() == QDialog::Accepted) {//покажи диалог пользователя
        bool ok = phoneBook.connectToDatabase(hostEdit->text(), dbEdit->text(),
                                              userEdit->text(), passEdit->text());//возьмем значения из всех полей

        if (ok) {
            saveDBButton->setEnabled(true);
            loadDBButton->setEnabled(true);
            connectDBButton->setText("Подключено");
            connectDBButton->setEnabled(false);
            QMessageBox::information(this, "Успех", "Подключено!");
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось подключиться!");
        }
    }
}

void MainWindow::onSaveToDatabase()
{
    if (phoneBook.saveToDatabase()) {
        QMessageBox::information(this, "Успех", "Сохранено в БД!");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить!");
    }
}

void MainWindow::onLoadFromDatabase()
{
    if (phoneBook.loadFromDatabase()) {
        updateTable();
        QMessageBox::information(this, "Успех", "Загружено из БД!");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось загрузить!");
    }
}

void MainWindow::updateTable()
{
    QVector<Contact> contacts = phoneBook.getAllContacts();
    contactsTable->setRowCount(contacts.size());

    for (int i = 0; i < contacts.size(); i++) {
        contactsTable->setItem(i, 0, new QTableWidgetItem(contacts[i].getFirstName()));
        contactsTable->setItem(i, 1, new QTableWidgetItem(contacts[i].getLastName()));
        contactsTable->setItem(i, 2, new QTableWidgetItem(contacts[i].getPatronymic()));
        contactsTable->setItem(i, 3, new QTableWidgetItem(contacts[i].getPhones().join(", ")));
        contactsTable->setItem(i, 4, new QTableWidgetItem(contacts[i].getEmail()));
        contactsTable->setItem(i, 5, new QTableWidgetItem(contacts[i].getAddress()));
        contactsTable->setItem(i, 6, new QTableWidgetItem(contacts[i].getBirthDate()));
    }
}

void MainWindow::fillInputsFromRow(int row)
{
    firstNameEdit->setText(contactsTable->item(row, 0)->text());
    lastNameEdit->setText(contactsTable->item(row, 1)->text());
    patronymicEdit->setText(contactsTable->item(row, 2)->text());

    phoneListWidget->clear();
    QStringList phones = contactsTable->item(row, 3)->text().split(", ");
    for (const QString& phone : phones) {
        if (!phone.isEmpty()) {
            phoneListWidget->addItem(phone);
        }
    }

    emailEdit->setText(contactsTable->item(row, 4)->text());
    addressEdit->setText(contactsTable->item(row, 5)->text());
    birthDateEdit->setText(contactsTable->item(row, 6)->text());
}

void MainWindow::clearInputs()
{
    firstNameEdit->clear();
    lastNameEdit->clear();
    patronymicEdit->clear();
    phoneEdit->clear();
    phoneListWidget->clear();
    emailEdit->clear();
    addressEdit->clear();
    birthDateEdit->clear();

    if (editMode) {
        editMode = false;
        addButton->setVisible(true);
        updateButton->setVisible(false);
    }
}

