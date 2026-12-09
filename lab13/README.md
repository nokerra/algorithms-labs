# Лабораторная работа №13: Алгоритмы Прима и Краскала. Минимальное остовное дерево

**Студент:** Хвостов Ростислав Романович

**Группа:** ПИЖ-б-о-25-2

**Вариант:** 11

## Цель работы
1. Изучить понятие минимального остовного дерева (Minimum Spanning Tree, MST) и его применение
2. Реализовать алгоритм Прима для построения MST в связном взвешенном графе
3. Реализовать алгоритм Краскала для построения MST с использованием системы непересекающихся множеств (DSU)
4. Сравнить эффективность алгоритмов Прима и Краскала на различных типах графов
5. Научиться применять MST для решения практических задач (сети связи, дорожные сети)

## Теоретическое обоснование
- Остовное дерево (Spanning Tree) - это подграф связного графа, который:
  1. Содержит все вершины исходного графа
  2. Является деревом (не содержит циклов)
  3. Имеет ровно V-1 рёбер

- Минимальное остовное дерево (Minimum Spanning Tree, MST) - остовное дерево с минимальной суммой весов рёбер.
- DSU (Disjoint Set Union) - структура данных для объединения множеств и проверки принадлежности элементов одному множеству

## Задание

**Код:**

```c++
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

const int INF = INT_MAX;

int primMST(int V, vector<vector<int>>& graph) {
    vector<int> minEdge(V, INF);
    vector<bool> inMST(V, false);
    int totalWeight = 0;
    minEdge[0] = 0;
    for (int i = 0; i < V; i++) {
        int u = -1;
        for (int j = 0; j < V; j++) {
            if (!inMST[j] && (u == -1 || minEdge[j] < minEdge[u])) u = j;
        }
        if (minEdge[u] == INF) return -1;
        inMST[u] = true;
        totalWeight += minEdge[u];
        for (int v = 0; v < V; v++) {
            if (graph[u][v] != 0 && !inMST[v] && graph[u][v] < minEdge[v]) minEdge[v] = graph[u][v];
        }
    }
    return totalWeight;
}

struct Edge {
    int u, v, weight;
    Edge(int u, int v, int w) : u(u), v(v), weight(w) {}
    bool operator<(const Edge& other) const { return weight < other.weight; }
};

class DSU {
    vector<int> parent, rank;
public:
    DSU(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int x, int y) {
        int rootX = find(x), rootY = find(y);
        if (rootX == rootY) return false;
        if (rank[rootX] < rank[rootY]) parent[rootX] = rootY;
        else if (rank[rootX] > rank[rootY]) parent[rootY] = rootX;
        else { parent[rootY] = rootX; rank[rootX]++; }
        return true;
    }
};

int kruskalMST(int V, vector<Edge>& edges, vector<Edge>& mstEdges, bool skipEdge = false, int skipU = -1, int skipV = -1) {
    sort(edges.begin(), edges.end());
    DSU dsu(V);
    int totalWeight = 0;
    mstEdges.clear();
    for (const Edge& e : edges) {
        if (skipEdge && e.u == skipU && e.v == skipV) continue;
        if (dsu.unite(e.u, e.v)) {
            totalWeight += e.weight;
            mstEdges.push_back(e);
            if ((int)mstEdges.size() == V - 1) break;
        }
    }
    if ((int)mstEdges.size() != V - 1) return -1;
    return totalWeight;
}

int main() {
	setlocale(LC_ALL, "ru");
	
    int V = 6;
    vector<Edge> edges = {
        {0, 1, 4}, {0, 2, 3}, {1, 2, 2}, {1, 3, 2},
        {2, 4, 3}, {3, 4, 5}, {4, 5, 5}
    };

    vector<vector<int>> graph(V, vector<int>(V, 0));
    for (auto& e : edges) {
        graph[e.u][e.v] = e.weight;
        graph[e.v][e.u] = e.weight;
    }

    cout << "Прим: " << primMST(V, graph) << endl;

    vector<Edge> mstEdges;
    int min1 = kruskalMST(V, edges, mstEdges);
    cout << "Краскал 1-й MST: " << min1 << endl;

    int secondMin = INF;
    for (const Edge& e : mstEdges) {
        vector<Edge> tempEdges;
        int w = kruskalMST(V, edges, tempEdges, true, e.u, e.v);
        if (w != -1 && w < secondMin) secondMin = w;
    }
    cout << "Краскал 2-й MST: " << secondMin << endl;

    cout << "Дороги для строительства:" << endl;
    for (const Edge& e : mstEdges) {
        cout << e.u << " - " << e.v << " (" << e.weight << ")" << endl;
    }

    DSU dsu(V);
    for (auto& e : edges) dsu.unite(e.u, e.v);
    vector<vector<int>> components;
    vector<bool> used(V, false);
    
    for (int i = 0; i < V; i++) {
        if (!used[i]) {
            int root = dsu.find(i);
            vector<int> comp;
            for (int j = 0; j < V; j++) {
                if (dsu.find(j) == root) {
                    comp.push_back(j);
                    used[j] = true;
                }
            }
            components.push_back(comp);
        }
    }

    if (components.size() > 1) {
        cout << "Граф не связный. Компоненты:" << endl;
        for (auto& comp : components) {
            for (int v : comp) cout << v << " ";
            cout << endl;
        }
    } else {
        cout << "Граф связный." << endl;
    }

    return 0;
}
```

![](./output1.png)

Вывод (1)

![](./output2.png)

Вывод (2)

## Контрольные вопросы
1. Что такое минимальное остовное дерево (MST)?
Ответ: это подграф, соединяющий все вершины без циклов с минимальной суммой весов рёбер.

2. Какие свойства имеет минимальное остовное дерево?
Ответ: свойство разреза (минимальное ребро через разрез входит в MST), свойство цикла (максимальное ребро в цикле не входит), единственность при уникальных весах.

3. В чём заключается идея алгоритма Прима?
Ответ: жадное наращивание дерева из одной вершины, на каждом шаге добавляется минимальное ребро к новой вершине.

4. Какова временная сложность алгоритма Прима на матрице смежности?
Ответ: O(V в квадрате).

5. Какова временная сложность алгоритма Прима с приоритетной очередью?
Ответ: O((V плюс E) log V).

6. В чём заключается идея алгоритма Краскала?
Ответ: сортировка всех рёбер по весу и добавление их в дерево, если они не создают цикл.

7. Что такое DSU и как она используется в алгоритме Краскала?
Ответ: система непересекающихся множеств, используется для быстрой проверки того, находятся ли две вершины в одной компоненте (создадут ли они цикл).

8. Какова временная сложность алгоритма Краскала?
Ответ: O(E log E) из-за сортировки рёбер.

9. В каких случаях алгоритм Прима эффективнее алгоритма Краскала?
Ответ: на плотных графах, где рёбер много.

10. В каких случаях алгоритм Краскала эффективнее алгоритма Прима?
Ответ: на разреженных графах, где рёбер мало.

11. Как проверить, что построенное дерево является минимальным?
Ответ: проверить выполнение свойств цикла и разреза для всех рёбер, либо сравнить с результатом другого алгоритма.

12. Что произойдёт, если граф не связный?
Ответ: алгоритмы не смогут охватить все вершины, будет построен минимальный остовный лес.

13. Как модифицировать алгоритмы для поиска максимального остовного дерева?
Ответ: изменить порядок сортировки рёбер на убывание (для Краскала) или искать максимум вместо минимума (для Прима).

14. Где применяются MST в реальной жизни?
Ответ: проектирование сетей связи, дорог, трубопроводов, кластеризация данных.

15. Как найти второй по минимальности вес MST?
Ответ: перебрать каждое ребро первого MST, временно удалять его и искать MST заново, выбирая минимальный из полученных весов, который больше первого MST.

## Выводы
1. Изучили понятие минимального остовного дерева (Minimum Spanning Tree, MST) и его применение
2. Реализовали алгоритм Прима для построения MST в связном взвешенном графе
3. Реализовали алгоритм Краскала для построения MST с использованием системы непересекающихся множеств (DSU)
4. Сравнили эффективность алгоритмов Прима и Краскала на различных типах графов
5. Научились применять MST для решения практических задач (сети связи, дорожные сети)
