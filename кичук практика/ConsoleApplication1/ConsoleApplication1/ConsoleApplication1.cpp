#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <cctype>
#include <sstream>
#include <limits>
#include <ctime>

using namespace std;

// Структура для хранения даты
struct Date {
    int day;
    int month;
    int year;
};

// Структура для хранения телефона
struct Phone {
    int countryCode;
    int cityCode;
    long long number;
};

// Перечисление для категорий контактов
enum class Group {
    WORK,
    FAMILY,
    FRIENDS,
    OTHERS
};

// Структура для хранения контакта
struct Contact {
    string lastName;
    string firstName;
    string middleName;
    Phone phone;
    Date birthday;
    string email;
    Group category;
};

// Функция для преобразования Group в строку
string groupToString(Group group) {
    switch (group) {
    case Group::WORK: return "WORK";
    case Group::FAMILY: return "FAMILY";
    case Group::FRIENDS: return "FRIENDS";
    case Group::OTHERS: return "OTHERS";
    default: return "UNKNOWN";
    }
}

// Функция для преобразования строки в Group
Group stringToGroup(const string& str) {
    string upperStr = str;
    transform(upperStr.begin(), upperStr.end(), upperStr.begin(), ::toupper);

    if (upperStr == "WORK") return Group::WORK;
    if (upperStr == "FAMILY") return Group::FAMILY;
    if (upperStr == "FRIENDS") return Group::FRIENDS;
    return Group::OTHERS;
}

// Функция для получения текущей даты
tm getCurrentTime() {
    time_t now = time(0);
    tm currentTime;
    localtime_s(&currentTime, &now);
    return currentTime;
}

// Валидация телефона
bool validatePhone(const Phone& phone) {
    return (phone.countryCode >= 1 && phone.countryCode <= 999 &&
        phone.number > 0);
}

// Валидация email
bool validateEmail(const string& email) {
    size_t atPos = email.find('@');
    if (atPos == string::npos) return false;

    size_t dotPos = email.find('.', atPos + 1);
    return (dotPos != string::npos);
}

// Валидация даты
bool validateDate(const Date& date) {
    if (date.year < 1900 || date.year > 2025) return false;
    if (date.month < 1 || date.month > 12) return false;

    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    // Проверка на високосный год
    bool isLeap = (date.year % 4 == 0 && date.year % 100 != 0) || (date.year % 400 == 0);
    if (isLeap && date.month == 2) daysInMonth[1] = 29;

    return (date.day >= 1 && date.day <= daysInMonth[date.month - 1]);
}

// Функция для безопасного ввода целого числа
int safeInputInt(const string& prompt, int minVal = INT_MIN, int maxVal = INT_MAX) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите число." << endl;
        }
        else if (value < minVal || value > maxVal) {
            cout << "Ошибка! Значение должно быть от " << minVal << " до " << maxVal << "." << endl;
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// Функция для безопасного ввода long long
long long safeInputLongLong(const string& prompt, long long minVal = 1) {
    long long value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите число." << endl;
        }
        else if (value < minVal) {
            cout << "Ошибка! Номер телефона должен быть положительным." << endl;
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// Функция для безопасного ввода строки
string safeInputString(const string& prompt, bool allowEmpty = false) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);

        if (!allowEmpty && value.empty()) {
            cout << "Ошибка! Поле не может быть пустым." << endl;
        }
        else {
            return value;
        }
    }
}

// Ввод даты
Date inputDate() {
    Date date;
    cout << "--- Ввод даты рождения ---" << endl;
    date.day = safeInputInt("День (1-31): ", 1, 31);
    date.month = safeInputInt("Месяц (1-12): ", 1, 12);
    date.year = safeInputInt("Год (1900-2025): ", 1900, 2025);

    while (!validateDate(date)) {
        cout << "Некорректная дата! Повторите ввод." << endl;
        date.day = safeInputInt("День (1-31): ", 1, 31);
        date.month = safeInputInt("Месяц (1-12): ", 1, 12);
        date.year = safeInputInt("Год (1900-2025): ", 1900, 2025);
    }

    return date;
}

// Ввод телефона
Phone inputPhone() {
    Phone phone;
    cout << "--- Ввод телефона ---" << endl;
    phone.countryCode = safeInputInt("Код страны (1-999): ", 1, 999);
    phone.cityCode = safeInputInt("Код города: ", 1, 9999);
    phone.number = safeInputLongLong("Номер телефона: ");
    return phone;
}

// Ввод категории
Group inputGroup() {
    cout << "--- Выбор категории ---" << endl;
    cout << "1. WORK (Работа)" << endl;
    cout << "2. FAMILY (Семья)" << endl;
    cout << "3. FRIENDS (Друзья)" << endl;
    cout << "4. OTHERS (Другое)" << endl;

    int choice = safeInputInt("Выберите категорию (1-4): ", 1, 4);
    switch (choice) {
    case 1: return Group::WORK;
    case 2: return Group::FAMILY;
    case 3: return Group::FRIENDS;
    default: return Group::OTHERS;
    }
}

// Добавление контакта
void addContact(vector<Contact>& contacts) {
    Contact newContact;

    cout << "\n=== Добавление нового контакта ===" << endl;
    newContact.lastName = safeInputString("Фамилия: ");
    newContact.firstName = safeInputString("Имя: ");
    newContact.middleName = safeInputString("Отчество: ");

    newContact.phone = inputPhone();
    while (!validatePhone(newContact.phone)) {
        cout << "Некорректный телефон! Повторите ввод." << endl;
        newContact.phone = inputPhone();
    }

    newContact.birthday = inputDate();

    newContact.email = safeInputString("Email: ");
    while (!validateEmail(newContact.email)) {
        cout << "Некорректный формат email! (должен содержать @ и точку после него)" << endl;
        newContact.email = safeInputString("Email: ");
    }

    newContact.category = inputGroup();

    contacts.push_back(newContact);
    cout << "Контакт успешно добавлен!" << endl;
}

// Обрезка строки
string truncateString(const string& str, size_t maxLen) {
    if (str.length() <= maxLen) return str;
    return str.substr(0, maxLen - 3) + "...";
}

// Вывод всех контактов в виде таблицы
void displayContacts(const vector<Contact>& contacts) {
    if (contacts.empty()) {
        cout << "\n=== Список контактов пуст ===" << endl;
        return;
    }

    cout << "\n=== Список контактов ===" << endl;

    // Определение ширины колонок
    int colWidths[] = { 18, 15, 15, 20, 15, 25, 12 };

    // Заголовок таблицы
    cout << left;
    cout << setw(colWidths[0]) << "Фамилия И.О."
        << setw(colWidths[1]) << "Телефон"
        << setw(colWidths[2]) << "Дата рожд."
        << setw(colWidths[3]) << "Email"
        << setw(colWidths[4]) << "Категория"
        << endl;

    cout << string(110, '-') << endl;

    // Вывод контактов
    for (const auto& contact : contacts) {
        string fullName = truncateString(contact.lastName + " " + contact.firstName.substr(0, 1) + "." +
            contact.middleName.substr(0, 1) + ".", colWidths[0]);

        string phoneStr = "+" + to_string(contact.phone.countryCode) + "(" +
            to_string(contact.phone.cityCode) + ")" + to_string(contact.phone.number);
        phoneStr = truncateString(phoneStr, colWidths[1]);

        string birthStr = to_string(contact.birthday.day) + "." +
            to_string(contact.birthday.month) + "." + to_string(contact.birthday.year);

        string emailStr = truncateString(contact.email, colWidths[3]);
        string categoryStr = groupToString(contact.category);

        cout << setw(colWidths[0]) << fullName
            << setw(colWidths[1]) << phoneStr
            << setw(colWidths[2]) << birthStr
            << setw(colWidths[3]) << emailStr
            << setw(colWidths[4]) << categoryStr
            << endl;
    }
    cout << endl;
}

// Поиск по маске (поддержка нескольких ключевых слов)
vector<size_t> searchContacts(const vector<Contact>& contacts, const string& mask) {
    vector<size_t> results;

    // Разбиваем маску на ключевые слова
    vector<string> keywords;
    stringstream ss(mask);
    string keyword;
    while (ss >> keyword) {
        keywords.push_back(keyword);
    }

    if (keywords.empty()) return results;

    for (size_t i = 0; i < contacts.size(); i++) {
        string fullName = contacts[i].lastName + " " + contacts[i].firstName;
        string searchStr = fullName;

        // Преобразуем в нижний регистр для регистронезависимого поиска
        transform(searchStr.begin(), searchStr.end(), searchStr.begin(), ::tolower);

        bool match = true;
        for (const auto& kw : keywords) {
            string lowerKw = kw;
            transform(lowerKw.begin(), lowerKw.end(), lowerKw.begin(), ::tolower);
            if (searchStr.find(lowerKw) == string::npos) {
                match = false;
                break;
            }
        }

        if (match) {
            results.push_back(i);
        }
    }

    return results;
}

// Функция поиска и вывода результатов
void searchAndDisplay(const vector<Contact>& contacts) {
    if (contacts.empty()) {
        cout << "\nСписок контактов пуст. Сначала добавьте контакты." << endl;
        return;
    }

    string mask = safeInputString("\nВведите поисковый запрос (одно или несколько слов): ");

    vector<size_t> results = searchContacts(contacts, mask);

    if (results.empty()) {
        cout << "\nКонтакты не найдены." << endl;
        return;
    }

    cout << "\nНайдено контактов: " << results.size() << endl;

    // Вывод найденных контактов
    vector<Contact> foundContacts;
    for (size_t idx : results) {
        foundContacts.push_back(contacts[idx]);
    }
    displayContacts(foundContacts);
}

// Удаление контакта по фамилии
void deleteContact(vector<Contact>& contacts) {
    if (contacts.empty()) {
        cout << "\nСписок контактов пуст. Удалять нечего." << endl;
        return;
    }

    string lastName = safeInputString("\nВведите фамилию контакта для удаления: ");

    vector<size_t> found;
    for (size_t i = 0; i < contacts.size(); i++) {
        if (contacts[i].lastName == lastName) {
            found.push_back(i);
        }
    }

    if (found.empty()) {
        cout << "Контакт с фамилией \"" << lastName << "\" не найден." << endl;
        return;
    }

    if (found.size() > 1) {
        cout << "Найдено несколько контактов с фамилией \"" << lastName << "\":" << endl;
        vector<Contact> temp;
        for (size_t idx : found) {
            temp.push_back(contacts[idx]);
        }
        displayContacts(temp);

        string firstName = safeInputString("Введите имя контакта для удаления: ");

        for (auto it = found.begin(); it != found.end(); ) {
            if (contacts[*it].firstName == firstName) {
                contacts.erase(contacts.begin() + *it);
                cout << "Контакт успешно удален!" << endl;
                return;
            }
            ++it;
        }
        cout << "Контакт с указанным именем не найден." << endl;
    }
    else {
        contacts.erase(contacts.begin() + found[0]);
        cout << "Контакт успешно удален!" << endl;
    }
}

// Редактирование контакта
void editContact(vector<Contact>& contacts) {
    if (contacts.empty()) {
        cout << "\nСписок контактов пуст. Редактировать нечего." << endl;
        return;
    }

    string lastName = safeInputString("\nВведите фамилию контакта для редактирования: ");

    vector<size_t> found;
    for (size_t i = 0; i < contacts.size(); i++) {
        if (contacts[i].lastName == lastName) {
            found.push_back(i);
        }
    }

    if (found.empty()) {
        cout << "Контакт с фамилией \"" << lastName << "\" не найден." << endl;
        return;
    }

    size_t index;
    if (found.size() > 1) {
        cout << "Найдено несколько контактов с фамилией \"" << lastName << "\":" << endl;
        vector<Contact> temp;
        for (size_t idx : found) {
            temp.push_back(contacts[idx]);
        }
        displayContacts(temp);

        string firstName = safeInputString("Введите имя контакта для редактирования: ");

        bool foundExact = false;
        for (size_t idx : found) {
            if (contacts[idx].firstName == firstName) {
                index = idx;
                foundExact = true;
                break;
            }
        }

        if (!foundExact) {
            cout << "Контакт с указанным именем не найден." << endl;
            return;
        }
    }
    else {
        index = found[0];
    }

    cout << "\n=== Редактирование контакта ===" << endl;
    cout << "Оставьте поле пустым, чтобы не изменять." << endl;

    string input;

    cout << "Фамилия (" << contacts[index].lastName << "): ";
    getline(cin, input);
    if (!input.empty()) contacts[index].lastName = input;

    cout << "Имя (" << contacts[index].firstName << "): ";
    getline(cin, input);
    if (!input.empty()) contacts[index].firstName = input;

    cout << "Отчество (" << contacts[index].middleName << "): ";
    getline(cin, input);
    if (!input.empty()) contacts[index].middleName = input;

    char editPhone;
    cout << "Редактировать телефон? (y/n): ";
    cin >> editPhone;
    cin.ignore();
    if (editPhone == 'y' || editPhone == 'Y') {
        contacts[index].phone = inputPhone();
        while (!validatePhone(contacts[index].phone)) {
            cout << "Некорректный телефон! Повторите ввод." << endl;
            contacts[index].phone = inputPhone();
        }
    }

    char editDate;
    cout << "Редактировать дату рождения? (y/n): ";
    cin >> editDate;
    cin.ignore();
    if (editDate == 'y' || editDate == 'Y') {
        contacts[index].birthday = inputDate();
    }

    char editEmail;
    cout << "Редактировать email? (y/n): ";
    cin >> editEmail;
    cin.ignore();
    if (editEmail == 'y' || editEmail == 'Y') {
        contacts[index].email = safeInputString("Email: ");
        while (!validateEmail(contacts[index].email)) {
            cout << "Некорректный формат email!" << endl;
            contacts[index].email = safeInputString("Email: ");
        }
    }

    char editCategory;
    cout << "Редактировать категорию? (y/n): ";
    cin >> editCategory;
    cin.ignore();
    if (editCategory == 'y' || editCategory == 'Y') {
        contacts[index].category = inputGroup();
    }

    cout << "Контакт успешно обновлен!" << endl;
}

// Сортировка по алфавиту
void sortByAlphabet(vector<Contact>& contacts) {
    sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
        string fullNameA = a.lastName + a.firstName;
        string fullNameB = b.lastName + b.firstName;
        return fullNameA < fullNameB;
        });
    cout << "Контакты отсортированы по алфавиту." << endl;
}

// Сортировка по дате рождения (от ближайших к будущим)
void sortByBirthday(vector<Contact>& contacts) {
    // Получаем текущую дату для определения "ближайших" дат
    tm currentTime = getCurrentTime();
    int currentDay = currentTime.tm_mday;
    int currentMonth = currentTime.tm_mon + 1;

    sort(contacts.begin(), contacts.end(), [currentDay, currentMonth](const Contact& a, const Contact& b) {
        // Функция для получения дня года
        auto dayOfYear = [](const Contact& c) {
            int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
            int days = 0;
            for (int i = 0; i < c.birthday.month - 1; i++) {
                days += daysInMonth[i];
            }
            days += c.birthday.day;
            return days;
            };

        int daysA = dayOfYear(a);
        int daysB = dayOfYear(b);

        // Если день рождения уже прошел в этом году, добавляем 365 для "следующего" года
        int currentDayOfYear = 0;
        for (int i = 0; i < currentMonth - 1; i++) {
            int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
            currentDayOfYear += daysInMonth[i];
        }
        currentDayOfYear += currentDay;

        if (daysA < currentDayOfYear) daysA += 365;
        if (daysB < currentDayOfYear) daysB += 365;

        return daysA < daysB;
        });
    cout << "Контакты отсортированы по дате рождения." << endl;
}

// Сохранение в файл
void saveToFile(const vector<Contact>& contacts, const string& filename) {
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Ошибка: Не удалось открыть файл для записи!" << endl;
        return;
    }

    for (const auto& contact : contacts) {
        file << contact.lastName << endl;
        file << contact.firstName << endl;
        file << contact.middleName << endl;
        file << contact.phone.countryCode << endl;
        file << contact.phone.cityCode << endl;
        file << contact.phone.number << endl;
        file << contact.birthday.day << endl;
        file << contact.birthday.month << endl;
        file << contact.birthday.year << endl;
        file << contact.email << endl;
        file << groupToString(contact.category) << endl;
        file << "---" << endl;
    }

    file.close();
    cout << "Данные сохранены в файл " << filename << endl;
}

// Загрузка из файла
void loadFromFile(vector<Contact>& contacts, const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Файл " << filename << " не найден. Создан новый список контактов." << endl;
        return;
    }

    contacts.clear();
    Contact contact;
    string line;
    int lineCount = 0;

    while (getline(file, line)) {
        if (line == "---") {
            contacts.push_back(contact);
            lineCount = 0;
            continue;
        }

        switch (lineCount) {
        case 0: contact.lastName = line; break;
        case 1: contact.firstName = line; break;
        case 2: contact.middleName = line; break;
        case 3: contact.phone.countryCode = stoi(line); break;
        case 4: contact.phone.cityCode = stoi(line); break;
        case 5: contact.phone.number = stoll(line); break;
        case 6: contact.birthday.day = stoi(line); break;
        case 7: contact.birthday.month = stoi(line); break;
        case 8: contact.birthday.year = stoi(line); break;
        case 9: contact.email = line; break;
        case 10: contact.category = stringToGroup(line); break;
        }
        lineCount++;
    }

    file.close();
    cout << "Загружено контактов: " << contacts.size() << endl;
}

// Дополнительная функция 1: Показать контакты по категории
void showByCategory(const vector<Contact>& contacts) {
    if (contacts.empty()) {
        cout << "\nСписок контактов пуст." << endl;
        return;
    }

    Group category = inputGroup();
    vector<Contact> filtered;

    for (const auto& contact : contacts) {
        if (contact.category == category) {
            filtered.push_back(contact);
        }
    }

    if (filtered.empty()) {
        cout << "\nКонтакты категории " << groupToString(category) << " не найдены." << endl;
    }
    else {
        cout << "\n=== Контакты категории " << groupToString(category) << " ===" << endl;
        displayContacts(filtered);
    }
}

// Дополнительная функция 2: Показать именинников в текущем месяце
void showBirthdaysThisMonth(const vector<Contact>& contacts) {
    if (contacts.empty()) {
        cout << "\nСписок контактов пуст." << endl;
        return;
    }

    tm currentTime = getCurrentTime();
    int currentMonth = currentTime.tm_mon + 1;

    vector<Contact> birthdays;

    for (const auto& contact : contacts) {
        if (contact.birthday.month == currentMonth) {
            birthdays.push_back(contact);
        }
    }

    if (birthdays.empty()) {
        cout << "\nВ текущем месяце нет именинников." << endl;
    }
    else {
        cout << "\n=== Именинники текущего месяца ===" << endl;
        displayContacts(birthdays);
    }
}

// Главное меню
void showMenu() {
    cout << "\n========================================" << endl;
    cout << "   СИСТЕМА УПРАВЛЕНИЯ КОНТАКТАМИ" << endl;
    cout << "========================================" << endl;
    cout << "1. Добавление контакта" << endl;
    cout << "2. Просмотр всех записей" << endl;
    cout << "3. Поиск по маске" << endl;
    cout << "4. Удаление контакта" << endl;
    cout << "5. Редактирование контакта" << endl;
    cout << "6. Сортировка по алфавиту" << endl;
    cout << "7. Сортировка по дате рождения" << endl;
    cout << "8. Показать контакты по категории" << endl;
    cout << "9. Показать именинников текущего месяца" << endl;
    cout << "0. Выход (с сохранением)" << endl;
    cout << "----------------------------------------" << endl;
    cout << "Выберите действие: ";
}

int main() {
    setlocale(LC_ALL, "Russian");

    vector<Contact> contacts;
    const string filename = "database.txt";

    // Загрузка данных при старте
    cout << "Загрузка данных..." << endl;
    loadFromFile(contacts, filename);

    int choice;
    do {
        showMenu();
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите число от 0 до 9." << endl;
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1:
            addContact(contacts);
            break;
        case 2:
            displayContacts(contacts);
            break;
        case 3:
            searchAndDisplay(contacts);
            break;
        case 4:
            deleteContact(contacts);
            break;
        case 5:
            editContact(contacts);
            break;
        case 6:
            sortByAlphabet(contacts);
            break;
        case 7:
            sortByBirthday(contacts);
            break;
        case 8:
            showByCategory(contacts);
            break;
        case 9:
            showBirthdaysThisMonth(contacts);
            break;
        case 0:
            cout << "\nСохранение данных..." << endl;
            saveToFile(contacts, filename);
            cout << "Программа завершена. До свидания!" << endl;
            break;
        default:
            cout << "Неверный выбор! Пожалуйста, выберите действие от 0 до 9." << endl;
        }
    } while (choice != 0);

    return 0;
}