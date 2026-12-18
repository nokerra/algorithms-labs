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
