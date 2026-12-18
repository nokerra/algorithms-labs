#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

vector<int> prefixFunc(const string& p) {
    int m = p.size();
    vector<int> pi(m, 0);
    for (int i = 1; i < m; ++i) {
        int j = pi[i - 1];
        while (j > 0 && p[i] != p[j]) j = pi[j - 1];
        if (p[i] == p[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

vector<int> kmpSearch(const string& t, const string& p) {
    vector<int> pos;
    int n = t.size(), m = p.size();
    if (m == 0 || m > n) return pos;
    vector<int> pi = prefixFunc(p);
    int j = 0;
    for (int i = 0; i < n; ++i) {
        while (j > 0 && t[i] != p[j]) j = pi[j - 1];
        if (t[i] == p[j]) ++j;
        if (j == m) {
            pos.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }
    return pos;
}

string replaceAllKMP(const string& t, const string& p, const string& rep) {
    vector<int> pos = kmpSearch(t, p);
    if (pos.empty()) return t;
    string res;
    int last = 0, m = p.size();
    for (int idx : pos) {
        if (idx >= last) {
            res += t.substr(last, idx - last) + rep;
            last = idx + m;
        }
    }
    res += t.substr(last);
    return res;
}

bool isPalindrome(const string& s) {
    string rev = s;
    reverse(rev.begin(), rev.end());
    return equal(s.begin(), s.end(), rev.begin());
}

int main() {
    setlocale(LC_ALL, "Russian");
    int mode;
    string text, pattern, replacement, word;
    cout << "Источник текста (1-Клавиатура, 2-Файл): ";
    cin >> mode;
    cin.ignore();
    if (mode == 2) {
        string fname;
        cout << "Имя файла: ";
        getline(cin, fname);
        ifstream in(fname);
        getline(in, text, '\0');
    } else {
        cout << "Введите текст: ";
        getline(cin, text);
    }
    cout << "Введите образец: ";
    getline(cin, pattern);
    vector<int> positions = kmpSearch(text, pattern);
    cout << "Позиции вхождений: ";
    for (int p : positions) cout << p << " ";
    cout << "\nСтрока для замены: ";
    getline(cin, replacement);
    cout << "Текст после замены: " << replaceAllKMP(text, pattern, replacement) << "\n";
    cout << "\nВведите слово для проверки на палиндром: ";
    cin >> word;
    cout << (isPalindrome(word) ? "Это палиндром\n" : "Это не палиндром\n");
    return 0;
}
