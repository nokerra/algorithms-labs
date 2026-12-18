# Лабораторная работа №16: Проектирование иерархии классов. Наследование и полиморфизм

**Студент:** Хвостов Ростислав Романович

**Группа:** ПИЖ-б-о-25-2

**Вариант:** 11

## Цель работы
Освоить принципы ООП: наследование, полиморфизм, абстрактные классы. Научиться проектировать иерархии классов, использовать паттерны проектирования и сериализацию данных.

## Теоретическое обоснование
- Наследование позволяет создавать новые классы на основе существующих, заимствуя их свойства и методы.
- Полиморфизм позволяет вызывать методы производных классов через указатель на базовый класс, используя ключевое слово virtual.
- Абстрактный класс - класс, содержащий хотя бы один чисто виртуальный метод (= 0). Нельзя создать объект такого класса.
- Паттерн «Стратегия» позволяет инкапсулировать разные алгоритмы и делать их взаимозаменяемыми.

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

using namespace std;

class Task {
public:
    string project, title, assignee, deadline;
    Task(string p, string t, string a, string d) : project(p), title(t), assignee(a), deadline(d) {}
    virtual ~Task() {}
    virtual void print() const = 0;
    virtual string serialize() const = 0;
};

class BugTask : public Task {
public:
    string severity;
    BugTask(string p, string t, string a, string d, string s) : Task(p, t, a, d), severity(s) {}
    void print() const override {
        cout << "[BUG] Проект: " << project << " | " << title << " | Исп: " << assignee << " | Срок: " << deadline << " | Крит: " << severity << "\n";
    }
    string serialize() const override {
        return "BUG|" + project + "|" + title + "|" + assignee + "|" + deadline + "|" + severity;
    }
};

class FeatureTask : public Task {
public:
    int points;
    FeatureTask(string p, string t, string a, string d, int pts) : Task(p, t, a, d), points(pts) {}
    void print() const override {
        cout << "[FEATURE] Проект: " << project << " | " << title << " | Исп: " << assignee << " | Срок: " << deadline << " | Баллы: " << points << "\n";
    }
    string serialize() const override {
        return "FEATURE|" + project + "|" + title + "|" + assignee + "|" + deadline + "|" + to_string(points);
    }
};

class SortStrategy {
public:
    virtual ~SortStrategy() {}
    virtual void sortTasks(vector<shared_ptr<Task>>& tasks) const = 0;
};

class SortByDeadline : public SortStrategy {
public:
    void sortTasks(vector<shared_ptr<Task>>& tasks) const override {
        sort(tasks.begin(), tasks.end(), [](const auto& a, const auto& b) { return a->deadline < b->deadline; });
    }
};

class SortByAssignee : public SortStrategy {
public:
    void sortTasks(vector<shared_ptr<Task>>& tasks) const override {
        sort(tasks.begin(), tasks.end(), [](const auto& a, const auto& b) { return a->assignee < b->assignee; });
    }
};

class TaskSystem {
    vector<shared_ptr<Task>> tasks;
    unique_ptr<SortStrategy> strategy;
public:
    void addTask(shared_ptr<Task> t) { tasks.push_back(t); }
    void setStrategy(unique_ptr<SortStrategy> s) { strategy = move(s); }
    void applySort() { if (strategy) strategy->sortTasks(tasks); }
    void showAll() const {
        for (const auto& t : tasks) t->print();
    }
    void save(const string& file) const {
        ofstream out(file);
        for (const auto& t : tasks) out << t->serialize() << "\n";
    }
    void load(const string& file) {
        tasks.clear();
        ifstream in(file);
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string type, p, t, a, d, extra;
            getline(ss, type, '|');
            getline(ss, p, '|');
            getline(ss, t, '|');
            getline(ss, a, '|');
            getline(ss, d, '|');
            getline(ss, extra, '|');
            if (type == "BUG") tasks.push_back(make_shared<BugTask>(p, t, a, d, extra));
            else if (type == "FEATURE") tasks.push_back(make_shared<FeatureTask>(p, t, a, d, stoi(extra)));
        }
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    TaskSystem sys;
    int choice;
    while (true) {
        cout << "\n1.Добавить 2.Показать 3.Сорт(Срок) 4.Сорт(Исполнитель) 5.Сохранить 6.Загрузить 0.Выход\n> ";
        cin >> choice;
        if (choice == 0) break;
        if (choice == 1) {
            int type;
            string p, t, a, d;
            cout << "Тип (1-Bug, 2-Feature): "; cin >> type;
            cout << "Проект: "; cin >> p;
            cout << "Задача: "; cin >> t;
            cout << "Исполнитель: "; cin >> a;
            cout << "Срок (ГГГГ-ММ-ДД): "; cin >> d;
            if (type == 1) {
                string s; cout << "Критичность: "; cin >> s;
                sys.addTask(make_shared<BugTask>(p, t, a, d, s));
            } else {
                int pts; cout << "Баллы: "; cin >> pts;
                sys.addTask(make_shared<FeatureTask>(p, t, a, d, pts));
            }
        } else if (choice == 2) {
            sys.showAll();
        } else if (choice == 3) {
            sys.setStrategy(make_unique<SortByDeadline>());
            sys.applySort();
        } else if (choice == 4) {
            sys.setStrategy(make_unique<SortByAssignee>());
            sys.applySort();
        } else if (choice == 5) {
            sys.save("tasks.txt");
        } else if (choice == 6) {
            sys.load("tasks.txt");
        }
    }
    return 0;
}

```

## Контрольные вопросы
1. Что такое наследование? Какие виды наследования есть в C++?
Ответ: Наследование — это механизм ООП, позволяющий создавать новый класс на основе существующего, заимствуя его поля и методы. В C++ существуют три вида наследования: открытое (public), защищённое (protected) и закрытое (private).
2. Что такое открытое (public) наследование? Какое отношение оно реализует?
Ответ: Открытое (public) наследование сохраняет уровни доступа public и protected членов базового класса в производном без изменений. Оно реализует отношение «является» (is-a), означающее, что производный класс является частным случаем базового.
3. Что такое виртуальный метод? Для чего он нужен?
Ответ: Виртуальный метод — это метод базового класса с ключевым словом virtual, который может быть переопределён в наследниках. Он нужен для реализации полиморфизма, чтобы при вызове метода через указатель на базовый класс выполнялась версия производного класса.
4. Что такое чисто виртуальный метод и абстрактный класс?
Ответ: Чисто виртуальный метод — это виртуальный метод без реализации, объявленный с помощью «= 0». Абстрактный класс — это класс, содержащий хотя бы один чисто виртуальный метод; создавать объекты такого класса напрямую нельзя.
5. Почему деструктор базового класса должен быть виртуальным?
Ответ: Виртуальный деструктор гарантирует, что при удалении объекта наследника через указатель на базовый класс сначала вызовется деструктор производного класса, а затем базового. Без него ресурсы наследника не освободятся, что приведёт к утечке памяти.
6. Что такое позднее связывание (динамический полиморфизм)?
Ответ: Позднее связывание — это определение конкретной реализации вызываемого виртуального метода во время выполнения программы, а не на этапе компиляции. Оно работает через таблицу виртуальных методов (vtable) при обращении к объекту по указателю или ссылке на базовый класс.
7. Как переопределить метод в производном классе? Что такое override?
Ответ: Для переопределения нужно объявить в производном классе метод с точно такой же сигнатурой, как у виртуального метода базового класса. Спецификатор override явно указывает компилятору на намерение переопределить метод и вызывает ошибку компиляции при несовпадении сигнатур.
8. Что такое RTTI? Как работает dynamic_cast?
Ответ: RTTI (Run-Time Type Information) — это механизм определения реального типа объекта во время выполнения программы. Оператор dynamic_cast безопасно преобразует указатель или ссылку базового класса к производному типу, возвращая nullptr (для указателей) или выбрасывая исключение при неудаче.
9. Как вызвать метод базового класса из производного?
Ответ: Для вызова метода базового класса из производного используется оператор разрешения области видимости с указанием имени родительского класса: ИмяБазовогоКласса::имяМетода().
10. Что такое диаграмма классов UML? Какие основные элементы?
Ответ: Диаграмма классов UML — это графическая схема, отображающая структуру классов системы и связи между ними. Основные элементы: прямоугольники классов (имя, поля, методы) и линии отношений (наследование, агрегация, композиция, зависимость).
11. Что такое паттерн «Стратегия»? Где он применяется?
Ответ: Паттерн «Стратегия» инкапсулирует семейство алгоритмов в отдельных классах с общим интерфейсом, делая их взаимозаменяемыми. Он применяется, когда нужно динамически менять поведение или алгоритм (например, способ сортировки, шифрования или расчёта) во время работы программы.
12. Что такое виртуальный деструктор? Почему он важен?
Ответ: Виртуальный деструктор — это деструктор базового класса, объявленный с ключевым словом virtual. Он критически важен для корректного освобождения памяти и предотвращения утечек при полиморфном удалении объектов наследников через указатель на базовый класс.

## Выводы
Освоили принципы ООП: наследование, полиморфизм, абстрактные классы. Научились проектировать иерархии классов, использовать паттерны проектирования и сериализацию данных.
