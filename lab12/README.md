# Лабораторная работа №12: Алгоритм Дейкстры. Алгоритм Флойда-Уоршелла

**Студент:** Хвостов Ростислав Романович

**Группа:** ПИЖ-б-о-25-2

**Вариант:** 11

## Цель работы
1. Реализовать алгоритм Дейкстры для нахождения кратчайших путей от одной вершины до всех остальных во взвешенном графе с неотрицательными весами
2. Реализовать алгоритм Флойда-Уоршелла для нахождения кратчайших путей между всеми парами вершин
3. Изучить особенности работы алгоритмов с графами, содержащими отрицательные веса
4. Научиться восстанавливать кратчайшие пути после выполнения алгоритмов
5. Сравнить временную сложность и области применения алгоритмов

## Теоретическое обоснование
- адача поиска кратчайшего пути - одна из классических задач теории
графов. Требуется найти путь между двумя вершинами графа, сумма весов
рёбер которого минимальна.

## Задание

**Код:**

```c++
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

const int INF = INT_MAX;

void dijkstra(int V, const vector<vector<pair<int, int>>>& adj, int start, vector<int>& dist, vector<int>& prev) {
    dist.assign(V, INF);
    prev.assign(V, -1);
    dist[start] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, start});
    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;
        for (auto edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                prev[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
}

vector<int> getDijkstraPath(int end, const vector<int>& prev) {
    vector<int> path;
    for (int at = end; at != -1; at = prev[at]) path.push_back(at);
    reverse(path.begin(), path.end());
    return path;
}

void floydWarshall(int V, const vector<vector<int>>& matrix, vector<vector<int>>& dist, vector<vector<int>>& next) {
    dist.assign(V, vector<int>(V, INF));
    next.assign(V, vector<int>(V, -1));
    for (int i = 0; i < V; i++) {
        dist[i][i] = 0;
        for (int j = 0; j < V; j++) {
            if (matrix[i][j] != 0) {
                dist[i][j] = matrix[i][j];
                next[i][j] = j;
            }
        }
    }
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }
            }
        }
    }
}

vector<int> getFloydPath(int u, int v, const vector<vector<int>>& next) {
    if (next[u][v] == -1) return {};
    vector<int> path = {u};
    while (u != v) {
        u = next[u][v];
        path.push_back(u);
    }
    return path;
}

int secondShortestPath(int V, const vector<vector<pair<int, int>>>& adj, int start, int end) {
    vector<int> dist1(V, INF), dist2(V, INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist1[start] = 0;
    pq.push({0, start});
    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (dist2[u] < d) continue;
        for (auto edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;
            int newDist = d + weight;
            if (dist1[v] > newDist) {
                dist2[v] = dist1[v];
                dist1[v] = newDist;
                pq.push({dist1[v], v});
            } else if (dist2[v] > newDist && dist1[v] < newDist) {
                dist2[v] = newDist;
                pq.push({dist2[v], v});
            }
        }
    }
    return dist2[end];
}

int main() {
    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    adj[0].push_back({1, 2}); adj[0].push_back({2, 5});
    adj[1].push_back({2, 1}); adj[1].push_back({3, 6});
    adj[2].push_back({3, 2}); adj[2].push_back({4, 3});
    adj[3].push_back({4, 1});

    vector<int> dist, prev;
    dijkstra(V, adj, 0, dist, prev);
    for (int i = 0; i < V; i++) {
        cout << "До " << i << ": " << dist[i] << " (путь: ";
        vector<int> path = getDijkstraPath(i, prev);
        for (int v : path) cout << v << " ";
        cout << ")" << endl;
    }

    vector<vector<int>> matrix(V, vector<int>(V, 0));
    for (int i = 0; i < V; i++) {
        for (auto edge : adj[i]) matrix[i][edge.first] = edge.second;
    }
    vector<vector<int>> fwDist, next;
    floydWarshall(V, matrix, fwDist, next);
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (i != j && fwDist[i][j] != INF) {
                cout << i << " -> " << j << ": " << fwDist[i][j] << " (путь: ";
                vector<int> path = getFloydPath(i, j, next);
                for (int v : path) cout << v << " ";
                cout << ")" << endl;
            }
        }
    }

    int start = 0, end = 4;
    cout << "Второй путь от " << start << " до " << end << ": " << secondShortestPath(V, adj, start, end) << endl;

    return 0;
}
```

![](./output1.png)

Вывод (1)

![](./output2.png)

Вывод (2)

## Контрольные вопросы
1. Какие условия должны выполняться для корректной работы алгоритма Дейкстры?
Ответ: все веса рёбер должны быть неотрицательными, граф может быть ориентированным или неориентированным.

2. Почему алгоритм Дейкстры не работает с отрицательными весами?
Ответ: он жадно фиксирует кратчайший путь к вершине и больше её не пересматривает, а отрицательное ребро позже может сделать этот путь короче.

3. Какова временная сложность алгоритма Дейкстры с приоритетной очередью?
Ответ: O((V плюс E) log V).

4.В чём заключается идея алгоритма Флойда-Уоршелла?
Ответ: на каждом шаге k разрешается использовать вершину k как промежуточную и проверяется, не станет ли путь короче через неё.

5. Какова временная сложность алгоритма Флойда-Уоршелла?
Ответ: O(V в кубе).

6. Как алгоритм Флойда-Уоршелла обнаруживает отрицательные циклы?
Ответ: если после работы алгоритма на главной диагонали матрицы расстояний появилось отрицательное число, значит вершина может дойти до себя с отрицательным весом.

7. В каких случаях предпочтительнее использовать алгоритм Дейкстры?
Ответ: когда нужны пути от одной вершины до всех остальных, веса неотрицательные, а граф разреженный.

8. В каких случаях предпочтительнее использовать алгоритм Флойда-Уоршелла?
Ответ: когда нужны пути между всеми парами вершин, граф небольшой или плотный, либо есть отрицательные веса без отрицательных циклов.

9. Как восстановить кратчайший путь после выполнения алгоритма Дейкстры?
Ответ: во время релаксации сохранять для каждой вершины её предка в массиве prev, затем пройти от конечной вершины назад до стартовой и перевернуть результат.

10. Как восстановить кратчайший путь после выполнения алгоритма Флойда-Уоршелла?
Ответ: использовать матрицу next, где хранится следующая вершина на пути от i к j. При улучшении пути через k обновлять next[i][j] = next[i][k], затем идти по ней от старта к финишу.

11. Что такое релаксация в контексте алгоритмов поиска кратчайших путей?
Ответ: это операция проверки, можно ли улучшить известное расстояние до вершины через текущую вершину, и если да, то обновление расстояния и предка.

12. Как можно оптимизировать алгоритм Дейкстры для разреженных графов?
Ответ: использовать приоритетную очередь на куче вместо линейного поиска минимума.

13. Какую память требует алгоритм Флойда-Уоршелла?
Ответ: O(V в квадрате) для хранения матрицы расстояний, а при восстановлении путей ещё столько же для матрицы next.

14. При каком количестве вершин алгоритм Флойда-Уоршелла становится неприменимым?
Ответ: строгой границы нет, но из-за сложности O(V в кубе) он становится слишком медленным начиная примерно с нескольких тысяч вершин.

15. Как модифицировать алгоритм Дейкстры для нахождения второго кратчайшего пути?
Ответ: хранить для каждой вершины два лучших расстояния вместо одного и обновлять их при релаксации, проверяя кандидатов через оба расстояния.

## Выводы
1. Реализовали алгоритм Дейкстры для нахождения кратчайших путей от одной вершины до всех остальных во взвешенном графе с неотрицательными весами
2. Реализовали алгоритм Флойда-Уоршелла для нахождения кратчайших путей между всеми парами вершин
3. Изучили особенности работы алгоритмов с графами, содержащими отрицательные веса
4. Научились восстанавливать кратчайшие пути после выполнения алгоритмов
5. Сравнили временную сложность и области применения алгоритмов
