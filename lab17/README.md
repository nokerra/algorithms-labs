# Лабораторная работа №17: Реализация мини-проекта с использованием алгоритмов и структур данных

**Студент:** Хвостов Ростислав Романович

**Группа:** ПИЖ-б-о-25-2

**Вариант:** 11

## Цель работы
Завершить разработку мини-проекта, реализовать алгоритмы STL (сортировка, поиск), механизм сериализации и обработки исключений, а также создать удобный консольный интерфейс.

## Теоретическое обоснование
- Сериализация - это процесс преобразования состояния объекта в форму, пригодную для сохранения (в файл) или передачи (по сети). Обратный процесс называется десериализацией.
- Исключение (exception) - это событие, которое нарушает нормальный ход выполнения программы. Механизм исключений позволяет отделить код обработки ошибок от основного кода программы.

## Задание

**UML диаграмма классов:**
![](./uml.png)

**Код:**

```c++
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <memory>
#include <stdexcept>
#include <limits>

using namespace std;

class Sport {
public:
    string name;
    int players, popularity;
    Sport(string n, int pl, int pop) : name(n), players(pl), popularity(pop) {}
    virtual ~Sport() {}
    virtual string getType() const = 0;
    virtual void print() const = 0;
    virtual string serialize() const = 0;
};

class Football : public Sport {
public:
    string fieldType;
    Football(string n, int pl, int pop, string f) : Sport(n, pl, pop), fieldType(f) {}
    string getType() const override { return "Футбол"; }
    void print() const override {
        cout << "[Футбол] " << name << " | Игроков: " << players << " | Популярность: " << popularity << " | Поле: " << fieldType << "\n";
    }
    string serialize() const override {
        return "FOOTBALL|" + name + "|" + to_string(players) + "|" + to_string(popularity) + "|" + fieldType;
    }
};

class Basketball : public Sport {
public:
    int hoopHeight;
    Basketball(string n, int pl, int pop, int h) : Sport(n, pl, pop), hoopHeight(h) {}
    string getType() const override { return "Баскетбол"; }
    void print() const override {
        cout << "[Баскетбол] " << name << " | Игроков: " << players << " | Популярность: " << popularity << " | Кольцо(см): " << hoopHeight << "\n";
    }
    string serialize() const override {
        return "BASKETBALL|" + name + "|" + to_string(players) + "|" + to_string(popularity) + "|" + to_string(hoopHeight);
    }
};

class Tennis : public Sport {
public:
    string court;
    Tennis(string n, int pl, int pop, string c) : Sport(n, pl, pop), court(c) {}
    string getType() const override { return "Теннис"; }
    void print() const override {
        cout << "[Теннис] " << name << " | Игроков: " << players << " | Популярность: " << popularity << " | Корт: " << court << "\n";
    }
    string serialize() const override {
        return "TENNIS|" + name + "|" + to_string(players) + "|" + to_string(popularity) + "|" + court;
    }
};

class SportSystem {
    vector<shared_ptr<Sport>> items;
    void checkEmpty() const {
        if (items.empty()) throw logic_error("Коллекция пуста");
    }
public:
    void add(shared_ptr<Sport> s) { items.push_back(s); }
    void showAll() const {
        checkEmpty();
        for (size_t i = 0; i < items.size(); ++i) {
            cout << i << ". ";
            items[i]->print();
        }
    }
    void remove(int idx) {
        checkEmpty();
        if (idx < 0 || idx >= static_cast<int>(items.size())) throw out_of_range("Индекс вне диапазона");
        items.erase(items.begin() + idx);
    }
    void sortByPlayers() {
        checkEmpty();
        sort(items.begin(), items.end(), [](const auto& a, const auto& b) { return a->players < b->players; });
    }
    void sortByPopularity() {
        checkEmpty();
        sort(items.begin(), items.end(), [](const auto& a, const auto& b) { return a->popularity > b->popularity; });
    }
    void findByName(const string& n) const {
        checkEmpty();
        bool found = false;
        for (const auto& s : items) {
            if (s->name == n) { s->print(); found = true; }
        }
        if (!found) cout << "Не найдено\n";
    }
    void findByType(const string& t) const {
        checkEmpty();
        bool found = false;
        for (const auto& s : items) {
            if (s->getType() == t) { s->print(); found = true; }
        }
        if (!found) cout << "Не найдено\n";
    }
    void save(const string& file) const {
        ofstream out(file);
        if (!out.is_open()) throw runtime_error("Ошибка открытия файла для записи");
        for (const auto& s : items) out << s->serialize() << "\n";
        if (out.fail()) throw runtime_error("Ошибка записи в файл");
    }
    void load(const string& file) {
        ifstream in(file);
        if (!in.is_open()) throw runtime_error("Не удалось открыть файл для чтения");
        items.clear();
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string type, n, pl, pop, extra;
            getline(ss, type, '|');
            getline(ss, n, '|');
            getline(ss, pl, '|');
            getline(ss, pop, '|');
            getline(ss, extra, '|');
            if (type == "FOOTBALL") items.push_back(make_shared<Football>(n, stoi(pl), stoi(pop), extra));
            else if (type == "BASKETBALL") items.push_back(make_shared<Basketball>(n, stoi(pl), stoi(pop), stoi(extra)));
            else if (type == "TENNIS") items.push_back(make_shared<Tennis>(n, stoi(pl), stoi(pop), extra));
            else throw runtime_error("Некорректный формат файла");
        }
    }
};

int readInt(const string& prompt, int minVal = -2147483647, int maxVal = 2147483647) {
    int val;
    cout << prompt;
    cin >> val;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Ожидалось число");
    }
    if (val < minVal || val > maxVal) throw out_of_range("Число вне допустимого диапазона");
    return val;
}

int main() {
    setlocale(LC_ALL, "Russian");
    SportSystem sys;
    while (true) {
        cout << "\n1.Добавить 2.Показать 3.Удалить 4.Сорт(Игроки) 5.Сорт(Популярность) 6.Поиск(Название) 7.Поиск(Вид) 8.Сохранить 9.Загрузить 0.Выход\n";
        try {
            int ch = readInt("> ", 0, 9);
            if (ch == 0) break;
            if (ch == 1) {
                int t = readInt("Вид (1-Футбол, 2-Баскетбол, 3-Теннис): ", 1, 3);
                string n; cout << "Название: "; cin >> n;
                int pl = readInt("Кол-во игроков (1-100): ", 1, 100);
                int pop = readInt("Популярность (1-10): ", 1, 10);
                if (t == 1) {
                    string f; cout << "Тип поля: "; cin >> f;
                    sys.add(make_shared<Football>(n, pl, pop, f));
                } else if (t == 2) {
                    int h = readInt("Высота кольца (100-400 см): ", 100, 400);
                    sys.add(make_shared<Basketball>(n, pl, pop, h));
                } else {
                    string c; cout << "Тип корта: "; cin >> c;
                    sys.add(make_shared<Tennis>(n, pl, pop, c));
                }
            } else if (ch == 2) {
                sys.showAll();
            } else if (ch == 3) {
                int idx = readInt("Индекс для удаления: ");
                sys.remove(idx);
            } else if (ch == 4) {
                sys.sortByPlayers();
                sys.showAll();
            } else if (ch == 5) {
                sys.sortByPopularity();
                sys.showAll();
            } else if (ch == 6) {
                string n; cout << "Название: "; cin >> n;
                sys.findByName(n);
            } else if (ch == 7) {
                string t; cout << "Вид (Футбол/Баскетбол/Теннис): "; cin >> t;
                sys.findByType(t);
            } else if (ch == 8) {
                string f; cout << "Имя файла (например sport.txt): "; cin >> f;
                sys.save(f);
            } else if (ch == 9) {
                string f; cout << "Имя файла (например sport.txt): "; cin >> f;
                sys.load(f);
            }
        } catch (const exception& e) {
            cerr << "Ошибка: " << e.what() << "\n";
        }
    }
    return 0;
}

```

## Контрольные вопросы
1. Что такое сериализация? Для чего она нужна?
Ответ: Сериализация — это процесс преобразования состояния объекта в формат, пригодный для сохранения в файл или передачи по сети. Она нужна для сохранения данных между запусками программы и обмена информацией между разными приложениями.
2. Какие способы сериализации в C++ вы знаете?
Ответ: В C++ применяются текстовая сериализация (через разделители, CSV, JSON, XML), бинарная сериализация (прямая запись байтов из памяти методами write/read) и сериализация с помощью сторонних библиотек (Boost.Serialization, Protobuf, nlohmann/json).
3. В чём преимущества и недостатки текстовой сериализации?
Ответ: Преимущества: высокая читаемость человеком и независимость от платформы. Недостатки: больший объём файлов и более низкая скорость обработки из-за необходимости преобразовывать данные в текст и обратно.
4. В чём преимущества и недостатки бинарной сериализации?
Ответ: Преимущества: высокая скорость работы и компактный размер файлов. Недостатки: полная нечитаемость человеком, зависимость от архитектуры процессора и сложности при сохранении динамических полей (например, строк и указателей).
5. Что такое исключение? Для чего нужен механизм исключений?
Ответ: Исключение — это событие, возникающее при выполнении программы и нарушающее её нормальный ход работы. Механизм исключений позволяет отделить код обработки ошибок от основной логики и избежать аварийного завершения программы.
6. Какие конструкции используются для работы с исключениями (try, catch, throw)?
Ответ: Блок try оборачивает код, в котором может возникнуть ошибка; оператор throw генерирует исключение и передаёт управление обработчику; блок catch перехватывает и обрабатывает исключение определённого типа.
7. В чём разница между catch (const std::exception& e) и catch (...)?
Ответ: Блок catch (const std::exception& e) перехватывает только стандартные исключения C++ и позволяет получить описание ошибки через метод e.what(). Блок catch (...) перехватывает абсолютно любые исключения (включая примитивные типы), но не даёт доступа к информации об ошибке.
8. Какие стандартные классы исключений вы знаете?
Ответ: Базовый класс std::exception, а также его производные: std::runtime_error (ошибки выполнения), std::logic_error (логические ошибки), std::out_of_range (выход за границы), std::invalid_argument (неверный аргумент) и std::bad_alloc (ошибка выделения памяти).
9. Как создать собственный класс исключения?
Ответ: Нужно создать новый класс, унаследовав его от std::exception или std::runtime_error, и передать сообщение об ошибке в конструктор базового класса либо переопределить метод what().
10. Почему деструкторы не должны выбрасывать исключения?
Ответ: Если деструктор выбросит исключение во время раскрутки стека при обработке другого исключения, программа не сможет обработать оба сразу и аварийно завершится вызовом std::terminate().
11. Как обрабатывать ошибки ввода данных пользователем с помощью исключений?
Ответ: После чтения через std::cin проверяется флаг std::cin.fail(), затем сбрасывается состояние потока (clear), очищается буфер (ignore) и выбрасывается исключение std::invalid_argument или std::out_of_range, которое перехватывается в блоке catch.
12. Как обрабатывать ошибки при работе с файлами с помощью исключений?
Ответ: После открытия файла проверяется метод is_open() (а при чтении/записи — флаг fail()), и при ошибке выбрасывается исключение std::runtime_error, которое перехватывается в catch для вывода сообщения пользователю.
13. Что такое RAII? Как он связан с исключениями?
Ответ: RAII — это принцип, при котором ресурс захватывается в конструкторе объекта и освобождается в его деструкторе. При выбросе исключения C++ гарантированно вызывает деструкторы всех локальных объектов при раскрутке стека, что защищает от утечек памяти и незакрытых файлов.
14. Как обрабатывать ошибки выделения памяти (std::bad_alloc)?
Ответ: Выделение динамической памяти через оператор new помещают в блок try, а в блоке catch (const std::bad_alloc& e) обрабатывают нехватку памяти, выводя сообщение об ошибке и корректно завершая операцию.
15. В каких ситуациях в вашем проекте используются исключения?
Ответ: В проекте исключения используются при ошибках открытия или записи файла (std::runtime_error), нечисловом вводе (std::invalid_argument), выходе числа или индекса за допустимые границы (std::out_of_range) и попытке работы с пустой коллекцией (std::logic_error).

## Выводы
Завершили разработку мини-проекта, реализовали алгоритмы STL (сортировка, поиск), механизм сериализации и обработки исключений, а также создали удобный консольный интерфейс.
