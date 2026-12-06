# Лабораторная работа №9: Бинарное дерево. Обходы. BST

**Студент:** Хвостов Ростислав Романович

**Группа:** ПИЖ-б-о-25-2

**Вариант:** 11

## Цель работы
Реализовать структуру данных «бинарное дерево» и изучить различные способы его обхода (прямой, симметричный, обратный, уровневый). Реализовать бинарное дерево поиска (BST) с операциями вставки, удаления и поиска. Освоить применение рекурсии для работы с деревьями. Проанализировать сложность операций в BST. Научиться визуализировать структуру дерева.

## Теоретическое обоснование
- Бинарное дерево - это иерархическая структура данных, в которой каждый узел имеет не более двух потомков: левый и правый
- Бинарное дерево поиска (BST) - это бинарное дерево, в котором для каждого узла выполняется условие: Все ключи в левом поддереве < ключ узла < все ключи в правом поддереве

## Задание

**Код:**

```c++
#include <iostream>
#include <queue>
#include <vector>
#include <ctime>

using namespace std;

struct Node {
	int data;
	Node* left;
	Node* right;
	Node(int val) {
		data = val;
		left = nullptr;
		right = nullptr;
	}
};

class BinaryTree {
private:
	Node* root;
	void preOrder(Node* node) {
		if (node == nullptr) {
			return;
		}
		cout << node->data << " ";
		preOrder(node->left);
		preOrder(node->right);
	}
	void inOrder(Node* node) {
		if (node == nullptr) {
			return;
		}
		inOrder(node->left);
		cout << node->data << " ";
		inOrder(node->right);
	}
	void postOrder(Node* node) {
		if (node == nullptr) {
			return;
		}
		postOrder(node->left);
		postOrder(node->right);
		cout << node->data << " ";
	}
	void destroy(Node* node) {
		if (node == nullptr) {
			return;
		}
		destroy(node->left);
		destroy(node->right);
		delete node;
	}
	bool findPath(Node* node, int key, vector<int>& path) {
		if (node == nullptr) {
			return false;
		}
		path.push_back(node->data);
		if (node->data == key) {
			return true;
		}
		if (findPath(node->left, key, path)) {
			return true;
		}
		if (findPath(node->right, key, path)) {
			return true;
		}
		path.pop_back();
		return false;
	}
public:
	BinaryTree() {
		root = nullptr;
	}
	~BinaryTree() {
		destroy(root);
	}
	void test() {
		root = new Node(10);
		root->left = new Node(5);
		root->right = new Node(15);
		root->left->left = new Node(3);
		root->left->right = new Node(7);
		root->right->right = new Node(20);
		root->left->right->left = new Node(6);
		root->right->right->left = new Node(18);
	}
	void printPreOrder() {
		preOrder(root);
		cout << endl;
	}
	void printInOrder() {
		inOrder(root);
		cout << endl;
	}
	void printPostOrder() {
		postOrder(root);
		cout << endl;
	}
	void levelOrder() {
		if (root == nullptr) {
			return;
		}
		queue<Node*> q;
		q.push(root);
		while (!q.empty()) {
			Node* current = q.front();
			q.pop();
			cout << current->data << " ";
			if (current->left != nullptr) {
				q.push(current->left);
			}
			if (current->right != nullptr) {
				q.push(current->right);
			}
		}
		cout << endl;
	}
	void printPath(int key) {
		vector<int> path;
		if (findPath(root, key, path)) {
			cout << "Ïóòü îò êîðíÿ äî óçëà " << key << ": ";
			for (int i = 0; i < (int)path.size(); i++) {
				cout << path[i] << " ";
			}
			cout << endl;
		}
		else {
			cout << "Óçåë " << key << " íå íàéäåí" << endl;
		}
	}
};

class BST {
private:
	Node* root;
	Node* first;
	Node* second;
	Node* prev;
	Node* insert(Node* node, int key) {
		if (node == nullptr) {
			return new Node(key);
		}
		if (key < node->data) {
			node->left = insert(node->left, key);
		}
		else if (key > node->data) {
			node->right = insert(node->right, key);
		}
		return node;
	}
	Node* findNode(Node* node, int key) {
		if (node == nullptr || node->data == key) {
			return node;
		}
		if (key < node->data) {
			return findNode(node->left, key);
		}
		return findNode(node->right, key);
	}
	Node* findMin(Node* node) {
		while (node->left != nullptr) {
			node = node->left;
		}
		return node;
	}
	Node* remove(Node* node, int key) {
		if (node == nullptr) {
			return nullptr;
		}
		if (key < node->data) {
			node->left = remove(node->left, key);
		}
		else if (key > node->data) {
			node->right = remove(node->right, key);
		}
		else {
			if (node->left == nullptr && node->right == nullptr) {
				delete node;
				return nullptr;
			}
			else if (node->left == nullptr) {
				Node* temp = node->right;
				delete node;
				return temp;
			}
			else if (node->right == nullptr) {
				Node* temp = node->left;
				delete node;
				return temp;
			}
			else {
				Node* minNode = findMin(node->right);
				node->data = minNode->data;
				node->right = remove(node->right, minNode->data);
			}
		}
		return node;
	}
	void inOrder(Node* node) {
		if (node == nullptr) {
			return;
		}
		inOrder(node->left);
		cout << node->data << " ";
		inOrder(node->right);
	}
	void checkSwap(Node* node) {
		if (node == nullptr) {
			return;
		}
		checkSwap(node->left);
		if (prev != nullptr && prev->data > node->data) {
			if (first == nullptr) {
				first = prev;
				second = node;
			}
			else {
				second = node;
			}
		}
		prev = node;
		checkSwap(node->right);
	}
	
	int height(Node* node) {
	    if (node == nullptr) return 0;
	    int l = height(node->left);
	    int r = height(node->right);
	    return 1 + (l > r ? l : r);
	}

	void destroy(Node* node) {
		if (node == nullptr) {
			return;
		}
		destroy(node->left);
		destroy(node->right);
		delete node;
	}
	
public:
	BST() {
		root = nullptr;
		first = nullptr;
		second = nullptr;
		prev = nullptr;
	}
	~BST() {
		destroy(root);
	}
	void insert(int key) {
		root = insert(root, key);
	}
	bool search(int key) {
		return findNode(root, key) != nullptr;
	}
	void swapValues(int a, int b) {
		Node* n1 = findNode(root, a);
		Node* n2 = findNode(root, b);
		if (n1 != nullptr && n2 != nullptr) {
			int temp = n1->data;
			n1->data = n2->data;
			n2->data = temp;
		}
	}
	void recover() {
		first = nullptr;
		second = nullptr;
		prev = nullptr;
		checkSwap(root);
		if (first != nullptr) {
			int temp = first->data;
			first->data = second->data;
			second->data = temp;
			cout << "Äåðåâî âîññòàíîâëåíî: ïåðåñòàâëåíû óçëû " << first->data << " è " << second->data << endl;
		}
		else {
			cout << "Ïåðåñòàíîâêà íå îáíàðóæåíà" << endl;
		}
	}

	int getMin() {
	    if (root == nullptr) return -1;
	    return findMin(root)->data;
	}
	
	int getMax() {
	    if (root == nullptr) return -1;
	    Node* node = root;
	    while (node->right != nullptr) node = node->right;
	    return node->data;
	}
	
	int height() {
	    return height(root);
	}

	void remove(int key) {
		root = remove(root, key);
	}
	void print() {
		inOrder(root);
		cout << endl;
	}
};

int main() {
	BinaryTree tree;
	tree.test();
	int key;
	cout << "Часть 1" << endl;
	cout << "Прямой обход (pre-order): ";
	tree.printPreOrder();
	cout << "Симметричный обход (in-order): ";
	tree.printInOrder();
	cout << "Обратный обход (post-order): ";
	tree.printPostOrder();
	cout << "Уровневый обход (level-order): ";
	tree.levelOrder();
	cout << "Введите значение узла: ";
	cin >> key;
	tree.printPath(key);

	BST bst;
	bst.insert(50);
	bst.insert(30);
	bst.insert(70);
	bst.insert(20);
	bst.insert(40);
	bst.insert(60);
	bst.insert(80);
	cout << endl;
	cout << "Часть 2" << endl;
	cout << "Симметричный обход BST: ";
	bst.print();
	cout << "Поиск 40: " << (bst.search(40) ? "найден" : "не найден") << endl;
	cout << "Поиск 100: " << (bst.search(100) ? "найден" : "не найден") << endl;
	bst.swapValues(20, 80);
	cout << "После перестановки 20 и 80: ";
	bst.print();
	bst.recover();
	cout << "После восстановления: ";
	bst.print();
	bst.remove(30);
	cout << "После удаления 30: ";
	bst.print();

	cout << endl << "Часть 3" << endl;
	BST bst3;
	srand(time(0));
	cout << "Случайные числа: ";
	for (int i = 0; i < 20; i++) {
	    int val = rand() % 100;
	    cout << val << " ";
	    bst3.insert(val);
	}
	cout << endl;
	cout << "Симметричный обход: ";
	bst3.print();
	cout << "Минимальный элемент: " << bst3.getMin() << endl;
	cout << "Максимальный элемент: " << bst3.getMax() << endl;
	cout << "Высота дерева: " << bst3.height() << endl;
	int delKey;
	cout << "Введите элемент для удаления: ";
	cin >> delKey;
	bst3.remove(delKey);
	cout << "После удаления: ";
	bst3.print();
}
```
![](./output1.png)

Вывод часть 1

![](./output2.png)

Вывод часть 2

![](./output3.png)

Вывод часть 3

## Контрольные вопросы
1. Что такое бинарное дерево? Из каких элементов оно состоит?
Ответ: Иерархическая структура, где каждый узел имеет не более двух детей. Состоит из узлов, содержащих значение, и ссылок на левого и правого потомка.

2. В чём отличие бинарного дерева от бинарного дерева поиска (BST)?
Ответ: В BST для любого узла все значения в левом поддереве меньше, а в правом больше значения узла. В обычном бинарном дереве такого порядка нет.

3. Какие существуют виды обхода бинарного дерева? В чём их особенности?
Ответ: Прямой pre-order корень-лево-право, симметричный in-order лево-корень-право, обратный post-order лево-право-корень, обход в ширину по уровням.

4. Какой обход даёт отсортированную последовательность для BST?
Ответ: Симметричный обход in-order.

5. Какова сложность операций поиска, вставки и удаления в BST? От чего она зависит?
Ответ: В среднем O(log n), в худшем O(n). Зависит от высоты дерева и степени его сбалансированности.

6. Что происходит с BST, если вставлять элементы в отсортированном порядке?
Ответ: Дерево вырождается в связный список с высотой n, операции становятся O(n).

7. Какие три случая нужно рассмотреть при удалении узла из BST?
Ответ: Узел без детей удаляется просто, узел с одним ребёнком заменяется этим ребёнком, узел с двумя детьми заменяется минимальным элементом правого поддерева или максимальным левого.

8. Как найти наименьший элемент в BST? Наибольший?
Ответ: Наименьший идти по левым ссылкам до конца, наибольший по правым ссылкам до конца.

9. Как вычислить высоту бинарного дерева рекурсивно?
Ответ: Высота равна 1 плюс максимум из высот левого и правого поддеревьев, для пустого дерева 0.

10. Что такое наименьший общий предок (LCA) двух узлов в дереве?
Ответ: Самый глубокий узел, который является предком обоих заданных узлов.

11. Как проверить, является ли бинарное дерево BST?
Ответ: Рекурсивно проверять, что значение узла больше максимума левого поддерева и меньше минимума правого, либо через in-order обход с проверкой возрастания.

12. Что такое сбалансированное дерево? Почему это важно для производительности?
Ответ: Дерево, где высоты поддеревьев отличаются незначительно. Это важно, потому что высота определяет сложность операций, у сбалансированного она O(log n).

13. Как преобразовать несбалансированное BST в сбалансированное?
Ответ: Получить отсортированный массив через in-order обход и построить из него сбалансированное дерево рекурсивно беря средний элемент.

14. Как восстановить дерево по массиву обхода (in-order + pre-order)?
Ответ: Первый элемент pre-order это корень, по нему находим позицию в in-order, левая часть даёт левое поддерево, правая правое, рекурсивно повторяем.

15. Как реализовать итеративный (не рекурсивный) обход бинарного дерева?
Ответ: Использовать стек, например для in-order идти влево складывая узлы в стек, затем извлекать узел, выводить его и переходить в правое поддерево.

## Выводы
Реализовали структуру данных «бинарное дерево» и изучили различные способы его обхода (прямой, симметричный, обратный, уровневый). Реализовали бинарное дерево поиска (BST) с операциями вставки, удаления и поиска. Освоили применение рекурсии для работы с деревьями. Проанализировали сложность операций в BST. Научились визуализировать структуру дерева.
