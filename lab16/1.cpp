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
