#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cmath>

using namespace std;
using namespace std::chrono;

// Часть 1

struct AVLNode {
    int key;
    int height;
    AVLNode* left;
    AVLNode* right;
    AVLNode(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

int getHeight(AVLNode* node) {
    if (node == nullptr) return 0;
    return node->height;
}

int getBalance(AVLNode* node) {
    if (node == nullptr) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

void updateHeight(AVLNode* node) {
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
}

AVLNode* rotateRight(AVLNode* top) {
    AVLNode* newTop = top->left;
    top->left = newTop->right;
    newTop->right = top;
    updateHeight(top);
    updateHeight(newTop);
    return newTop;
}

AVLNode* rotateLeft(AVLNode* top) {
    AVLNode* newTop = top->right;
    top->right = newTop->left;
    newTop->left = top;
    updateHeight(top);
    updateHeight(newTop);
    return newTop;
}

AVLNode* balance(AVLNode* node) {
    if (node == nullptr) return node;
    updateHeight(node);
    int balanceFactor = getBalance(node);
    if (balanceFactor > 1) {
        if (getBalance(node->left) < 0) node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balanceFactor < -1) {
        if (getBalance(node->right) > 0) node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

AVLNode* avlInsert(AVLNode* node, int key) {
    if (node == nullptr) return new AVLNode(key);
    if (key < node->key) node->left = avlInsert(node->left, key);
    else if (key > node->key) node->right = avlInsert(node->right, key);
    else return node;
    return balance(node);
}

AVLNode* findMin(AVLNode* node) {
    while (node->left != nullptr) node = node->left;
    return node;
}

AVLNode* avlRemove(AVLNode* node, int key) {
    if (node == nullptr) return node;
    if (key < node->key) node->left = avlRemove(node->left, key);
    else if (key > node->key) node->right = avlRemove(node->right, key);
    else {
        if (node->left == nullptr || node->right == nullptr) {
            AVLNode* child = (node->left != nullptr) ? node->left : node->right;
            delete node;
            return child;
        }
        AVLNode* smallestInRight = findMin(node->right);
        node->key = smallestInRight->key;
        node->right = avlRemove(node->right, smallestInRight->key);
    }
    return balance(node);
}

bool avlContains(AVLNode* node, int key) {
    while (node != nullptr) {
        if (key == node->key) return true;
        node = (key < node->key) ? node->left : node->right;
    }
    return false;
}

bool avlIsBalanced(AVLNode* node) {
    if (node == nullptr) return true;
    if (abs(getBalance(node)) > 1) return false;
    return avlIsBalanced(node->left) && avlIsBalanced(node->right);
}

void avlDestroy(AVLNode* node) {
    if (node == nullptr) return;
    avlDestroy(node->left);
    avlDestroy(node->right);
    delete node;
}


// Часть 2

struct TrieNode {
    TrieNode* children[36];
    bool isEndOfWord;
    TrieNode() : isEndOfWord(false) {
        for (int i = 0; i < 36; i++) children[i] = nullptr;
    }
};

int charIndex(char c) {
    if (c >= 'a' && c <= 'z') return c - 'a';
    if (c >= '0' && c <= '9') return 26 + (c - '0');
    return -1;
}

struct Trie {
    TrieNode* root;
    Trie() : root(new TrieNode()) {}

    void insert(const string& word) {
        TrieNode* current = root;
        for (char c : word) {
            int index = charIndex(c);
            if (index < 0) continue;
            if (current->children[index] == nullptr)
                current->children[index] = new TrieNode();
            current = current->children[index];
        }
        current->isEndOfWord = true;
    }

    bool search(const string& word) {
        TrieNode* current = root;
        for (char c : word) {
            int index = charIndex(c);
            if (index < 0) return false;
            if (current->children[index] == nullptr) return false;
            current = current->children[index];
        }
        return current->isEndOfWord;
    }

    bool startsWith(const string& prefix) {
        TrieNode* current = root;
        for (char c : prefix) {
            int index = charIndex(c);
            if (index < 0) return false;
            if (current->children[index] == nullptr) return false;
            current = current->children[index];
        }
        return true;
    }

    void destroy(TrieNode* node) {
        if (node == nullptr) return;
        for (int i = 0; i < 36; i++) destroy(node->children[i]);
        delete node;
    }

    ~Trie() { destroy(root); }
};


// Часть 3

struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;
    BSTNode(int k) : key(k), left(nullptr), right(nullptr) {}
};

BSTNode* bstInsert(BSTNode* node, int key) {
    if (node == nullptr) return new BSTNode(key);
    if (key < node->key) node->left = bstInsert(node->left, key);
    else if (key > node->key) node->right = bstInsert(node->right, key);
    return node;
}

bool bstContains(BSTNode* node, int key) {
    while (node != nullptr) {
        if (key == node->key) return true;
        node = (key < node->key) ? node->left : node->right;
    }
    return false;
}

void bstDestroy(BSTNode* node) {
    if (node == nullptr) return;
    bstDestroy(node->left);
    bstDestroy(node->right);
    delete node;
}

double timeAvlInsert(const vector<int>& data) {
    AVLNode* root = nullptr;
    auto start = high_resolution_clock::now();
    for (int v : data) root = avlInsert(root, v);
    auto end = high_resolution_clock::now();
    avlDestroy(root);
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

double timeBstInsert(const vector<int>& data) {
    BSTNode* root = nullptr;
    auto start = high_resolution_clock::now();
    for (int v : data) root = bstInsert(root, v);
    auto end = high_resolution_clock::now();
    bstDestroy(root);
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

double timeAvlSearch(const vector<int>& data, const vector<int>& queries) {
    AVLNode* root = nullptr;
    for (int v : data) root = avlInsert(root, v);
    auto start = high_resolution_clock::now();
    int found = 0;
    for (int q : queries) if (avlContains(root, q)) found++;
    auto end = high_resolution_clock::now();
    avlDestroy(root);
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

double timeBstSearch(const vector<int>& data, const vector<int>& queries) {
    BSTNode* root = nullptr;
    for (int v : data) root = bstInsert(root, v);
    auto start = high_resolution_clock::now();
    int found = 0;
    for (int q : queries) if (bstContains(root, q)) found++;
    auto end = high_resolution_clock::now();
    bstDestroy(root);
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

vector<int> makeRandom(int n) {
    vector<int> data;
    for (int i = 0; i < n; i++) data.push_back(rand() % (n * 10));
    return data;
}

vector<int> makeSorted(int n) {
    vector<int> data;
    for (int i = 0; i < n; i++) data.push_back(i);
    return data;
}


int main() {
    srand(42);


    cout << "Часть 1" << endl;
    AVLNode* avlRoot = nullptr;
    int avlValues[] = {10, 20, 30, 40, 50, 25, 5, 35, 45, 15};
    for (int v : avlValues) avlRoot = avlInsert(avlRoot, v);

    cout << "contains 25: " << avlContains(avlRoot, 25) << endl;
    cout << "contains 99: " << avlContains(avlRoot, 99) << endl;
    cout << "is balanced: " << avlIsBalanced(avlRoot) << endl;

    avlRoot = avlRemove(avlRoot, 40);
    avlRoot = avlRemove(avlRoot, 10);

    cout << "contains 40 after removal: " << avlContains(avlRoot, 40) << endl;
    cout << "is balanced: " << avlIsBalanced(avlRoot) << endl;
    avlDestroy(avlRoot);


    cout << "Часть 2" << endl;
    Trie trie;
    trie.insert("cat");
    trie.insert("car");
    trie.insert("dog");
    trie.insert("cart");
    trie.insert("cat123");
    trie.insert("a1b2");

    cout << "search cat: " << trie.search("cat") << endl;
    cout << "search cattle: " << trie.search("cattle") << endl;
    cout << "search cat123: " << trie.search("cat123") << endl;
    cout << "startsWith ca: " << trie.startsWith("ca") << endl;
    cout << "startsWith do: " << trie.startsWith("do") << endl;
    cout << "startsWith ba: " << trie.startsWith("ba") << endl;
    cout << "startsWith cat1: " << trie.startsWith("cat1") << endl;


    cout << "Часть 3" << endl;
    cout << "Время в миллисекундах" << endl;
    cout << "Тип данных | N     | AVL вставка | BST вставка | AVL поиск | BST поиск" << endl;
    cout << "-----------|-------|-------------|-------------|-----------|----------" << endl;

    int sizes[] = {1000, 5000, 10000};

    for (int n : sizes) {
        vector<int> data = makeRandom(n);
        vector<int> queries = makeRandom(n);
        double avlIns = timeAvlInsert(data);
        double bstIns = timeBstInsert(data);
        double avlSrch = timeAvlSearch(data, queries);
        double bstSrch = timeBstSearch(data, queries);
        cout << "Случайные  | " << n << "\t| "
             << avlIns << "\t\t| " << bstIns << "\t\t| "
             << avlSrch << "\t| " << bstSrch << "\n";
    }

    cout << endl;

    for (int n : sizes) {
        vector<int> data = makeSorted(n);
        vector<int> queries = makeRandom(n);
        double avlIns = timeAvlInsert(data);
        double bstIns = timeBstInsert(data);
        double avlSrch = timeAvlSearch(data, queries);
        double bstSrch = timeBstSearch(data, queries);
        cout << "Отсортир.  | " << n << "\t| "
             << avlIns << "\t\t| " << bstIns << "\t\t| "
             << avlSrch << "\t| " << bstSrch << "\n";
    }

    return 0;
}