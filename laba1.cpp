#include <iostream>
#include <vector>
#include <limits>
#include <iomanip>
#include <algorithm>

using namespace std;

const int infinity = 1e9; // приблизительное значение "бесконечности"

void Deikstra(const vector<vector<int>>& Matrica, int V, int start, vector<int>& shortest, vector<int>& pred)
{
    fill(shortest.begin(), shortest.end(), infinity); // заполнение вектора значениями infinity 
    fill(pred.begin(), pred.end(), -1); // -1 будет означать, что вершина не имеет предшествующей

    shortest[start] = 0; // расстояние от начальной вершины до самой себя 

    vector<bool> visited(V, false); // вектор, в котором изначально все вершины обозначены как непомеченные

    // алгоритм Дейкстры
    for (int i = 0; i < V; ++i)
    {
        int u = -1;
        for (int j = 0; j < V; ++j)
        {
            if (!visited[j] && (u == -1 || shortest[j] < shortest[u]))
                u = j;
        }

        visited[u] = true; // пометка, что вершина посещена

        for (int v = 0; v < V; ++v) // идем по всем вершинам и проверяем их смежность с u
        {
            if (Matrica[u][v] != infinity) // проверяем существует ли ребро между этими вершинами 
            {
                int weight = Matrica[u][v]; // получаем вес ребра
                if (shortest[v] > shortest[u] + weight)
                {
                    shortest[v] = shortest[u] + weight;
                    //cout << "От " << u + 1 << " до " << v + 1 << " = " << shortest[v] << endl;
                    pred[v] = u; // запоминаем предшествующую вершину
                }
            }
        }
    }
}

void BellmanFord(const vector<vector<int>>& Matrica2, int V, int start, vector<int>& shortest, vector<int>& pred)
{
    fill(shortest.begin(), shortest.end(), infinity); // заполнение вектора значениями infinity
    fill(pred.begin(), pred.end(), -1); // -1 будет означать, что вершина не имеет предшествующей


    shortest[start] = 0; // расстояние от начальной вершины до самой себя 

    // алгоритм Беллмана-Форда
    for (int i = 0; i < V - 1; ++i)
    {
        for (int u = 0; u < V; ++u)
        {
            for (int v = 0; v < V; ++v)
            {
                if (Matrica2[u][v] != infinity) // проверяем существует ли ребро между этими вершинами 
                {
                    int weight = Matrica2[u][v]; // получаем вес ребра
                    if (shortest[v] > shortest[u] + weight)
                    {
                        shortest[v] = shortest[u] + weight; // обновляем оценку кратчайшего пути до вершины v
                        pred[v] = u; // запоминаем предшествующей вершины
                    }
                }
            }
        }
    }

    // проверка наличия циклов отрицательного веса
    for (int u = 0; u < V; ++u)
    {
        for (int v = 0; v < V; ++v)
        {
            if (Matrica2[u][v] != infinity) // проверка наличия ребра между вершинами u и v
            {
                int weight = Matrica2[u][v]; // получаем веса ребра
                if (shortest[v] > shortest[u] + weight) // проверка наличия цикла отрицательного веса
                {
                    cout << "Граф содержит цикл отрицательного веса!" << endl;

                    vector<int> cycle; // вектор для хранения вершин цикла отрицательного веса
                    for (int at = v; at != u; at = pred[at])
                    {
                        cycle.push_back(at);
                    }
                    cycle.push_back(u);

                    cout << "Вершины цикла отрицательного веса: ";
                    for (int j = cycle.size() - 1; j >= 0; --j)
                    {
                        cout << cycle[j] + 1 << " ";
                    }
                    cout << endl;
                    exit(0); // завершение программы
                }
            }
        }
    }
}

void FloydWarshall(const vector<vector<int>>& Matrica, int V)
{
    vector<vector<int>> dist(V, vector<int>(V, infinity)); // создаем двумерную матрицу для хранения кратчайших расстояний между всеми парами вершин

    for (int i = 0; i < V; ++i) // инициализируем матрицу весами существующих ребер
    {
        for (int j = 0; j < V; ++j)
        {
            dist[i][j] = Matrica[i][j];
        }
    }

    for (int k = 0; k < V; ++k) // применяем алгоритм Флойда-Уоршелла для поиска кратчайших путей 
    {
        for (int i = 0; i < V; ++i)
        {
            for (int j = 0; j < V; ++j)
            {
                if (dist[i][k] != infinity && dist[k][j] != infinity && dist[i][k] + dist[k][j] < dist[i][j])
                {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    // выводим кратчайшие расстояния между всеми парами вершин
    cout << endl;
    cout << "************** Алгоритм Флойда-Уоршелла **************" << endl;
    cout << "         Кратчайшие расстояния между всеми парами вершин:" << endl;
    // Вывод первой строки с номерами вершин
    cout << setw(5) << " ";
    for (int i = 0; i < V; ++i)
        cout << setw(8) << i + 1;
    cout << endl;

    for (int i = 0; i < V; ++i)
    {
        // Вывод первого столбца с номерами вершин
        cout << setw(5) << i + 1;
        for (int j = 0; j < V; ++j)
        {
            if (dist[i][j] == infinity)
                cout << setw(8) << "INF";
            else
                cout << setw(8) << dist[i][j];
        }
        cout << endl;
    }
}

void Print(int start, const vector<int>& pred)
{
    cout << "         Вершины, входящие в путь:" << endl;

    // цикл по всем вершинам, к выводу путей от начальной вершины до каждой из остальных
    for (int i = 0; i < pred.size(); ++i)
    {
        if (i != start)
        {
            vector<int> path; // вектор, который будет хранить вершины пути

            // цикл формирования пути в обратном порядке
            for (int at = i; at != -1; at = pred[at])
            {
                path.push_back(at);
            }

            cout << "от вершины " << start + 1 << " до вершины " << i + 1 << ": ";

            // цикл вывода пути
            for (int j = path.size() - 1; j >= 0; --j)
            {
                cout << path[j] + 1 << " ";
            }
            cout << endl;
        }
    }
}

struct Edge {
    int from, to, weight;
};

void IsolatedVertices(int V, vector<int>& parentKruskala) // функция для создания изолированных вершин, т.е. каждая вершина будет рассматриваться как отдельное множество
{
    for (int i = 1; i <= V; ++i) {
        parentKruskala[i] = -1;
    }
}

int findRoot(int vertex, vector<int>& parentKruskala)  // функция для нахождения корня дерева для данной вершины
{
    if (parentKruskala[vertex] == -1) // "если вершина с номером vertex является корнем"
        return vertex;  // возвращаем номер вершины
    else
        return findRoot(parentKruskala[vertex], parentKruskala); // продолжаем искать корень
}

void unionTrees(int root1, int root2, vector<int>& parentKruskala)// функция для объединения двух деревьев по их корням
{
    parentKruskala[root1] = root2; // делаем вершину с корнем root1 родителем для вершины с корнем root2
}

void Kruskala(vector<vector<int>>& info, int V, vector<Edge>& result) // алгоритм Крускала для поиска минимального остовного дерева
{
    vector<int> parentKruskala(V + 1, -1);// вектор, в котором хранится инф-ция о принадлежности каждой вершины какому-то множеству
    IsolatedVertices(V, parentKruskala);

    sort(info.begin(), info.end(), [](const vector<int>& a, const vector<int>& b) // сортируем рёбра по весу
        {
            return a[2] < b[2];
        });

    for (const auto& edgeInfo : info) // синтаксис диапазонного цикла (range-based for loop), который позволяет удобно итерироваться по элементам контейнера info.
    {
        int from = edgeInfo[0], to = edgeInfo[1], weight = edgeInfo[2];

        // находим корни деревьев для соединенных вершин
        int root1 = findRoot(from, parentKruskala);
        int root2 = findRoot(to, parentKruskala);

        // если вершины не находятся в одном и том же дереве, добавляем ребро к результату и объединяем деревья
        if (root1 != root2) {
            result.push_back({ from, to, weight });
            unionTrees(root1, root2, parentKruskala);
        }
    }
}

void Prim(const vector<vector<int>>& MatricaPrima, int V, vector<int>& parent)
{
    vector<bool> inTree(V, false); // находится ли вершина в оставном дереве
    vector<int> key(V, infinity); // хранение минимальных весов ребер, связывающих вершины оставного дерева

    int start = 0;
    key[start] = 0;

    for (int i = 0; i < V - 1; ++i)
    {
        // выбираем вершину с минимальным ключом, которая еще не включена в остовное дерево
        int u = -1;
        for (int j = 0; j < V; ++j)
        {
            if (!inTree[j] && (u == -1 || key[j] < key[u]))
                u = j;
        }

        inTree[u] = true; // включаем выбранную вершину в остовное дерево

        // обновление ключи смежных вершин, если вес ребра меньше текущего ключа
        for (int v = 0; v < V; ++v)
        {
            if (!inTree[v] && MatricaPrima[u][v] != infinity && MatricaPrima[u][v] < key[v])
            {
                key[v] = MatricaPrima[u][v];
                parent[v] = u;
            }
        }
    }
}

int main()
{
    setlocale(LC_ALL, "RUS");
    system("color F0");

    int V = 10; // кол-во вершин

    vector<vector<int>> Matrica(V, vector<int>(V, infinity)); // создание матрицу смежности размером V на V со всеми значениями, равными infinity
    vector<vector<int>> Matrica2(V, vector<int>(V, infinity)); // создание матрицу смежности размером V на V со всеми значениями, равными infinity
    vector<vector<int>> MatricaPrima(V, vector<int>(V, infinity)); // матрица смежности для алгоритма прима

    // информация о ребрах графа для алгоритма Дейкстры 
    vector<vector<int>> info = {
       {1, 2, 5},
       {1, 3, 4},
       {2, 3, 5},
       {2, 4, 3},
       {3, 4, 3},
       {3, 6, 6},
       {4, 5, 7},
       {5, 7, 1},
       {5, 9, 3},
       {6, 5, 6},
       {6, 7, 3},
       {7, 8, 7},
       {8, 10, 2},
       {9, 8, 4},
       {9, 10, 1}
    };
    // заполнение матрицы смежности
    for (int i = 0; i < info.size(); ++i)
    {
        int u = info[i][0] - 1; // начальная вершина i-го ребра
        int v = info[i][1] - 1; // конечная вершина i-го ребра
        int weight = info[i][2]; // третий элемент вложенного вектора, вес ребра
        Matrica[u][v] = weight; // записываем вес ребра в матрицу смежности
        MatricaPrima[u][v] = weight;
        MatricaPrima[v][u] = weight; // так как граф неориентированный
    }

    // информация о ребрах графа для алгоритма Беллмана-Форда без цикла отрицательного веса
    vector<vector<int>> info2 = {
      {1, 2, -5},
      {1, 3, 4},
      {2, 3, -5},
      {2, 4, 3},
      {3, 4, 3},
      {3, 6, -6},
      {4, 5, -7},
      {5, 7, 1},
      {5, 9, 3},
      {6, 5, -6},
      {6, 7, 3},
      {7, 8, 7},
      {8, 10, 2},
      {9, 8, 4},
      {9, 10, 1}
    };

    // информация о ребрах графа для алгоритма Беллмана-Форда с циклом отрицательного веса
   /* vector<vector<int>> info2 = {
      {1, 2, -5},
      {1, 3, 4},
      {2, 3, -5},
      {2, 4, 3},
      {3, 4, 3},
      {3, 6, -6},
      {4, 5, -7},
      {5, 7, 1},
      {5, 9, 3},
      {6, 5, -6},
      {6, 7, 3},
      {7, 8, 7},
      {8, 9, -5},
      {8, 10, 2},
      {9, 8, 4},
      {9, 10, 1}
    };*/
    // заполняем матрицу
    for (int i = 0; i < info2.size(); ++i)
    {
        int u = info2[i][0] - 1;
        int v = info2[i][1] - 1;
        int weight = info2[i][2];
        Matrica2[u][v] = weight;
    }

    int start = 1; // начальная и конечные вершины
    --start; // приводим номера начальной и конечной вершин к стандартной индексации

    vector<int> shortest(V); // вектор размером V для хранения кратчайших расстояний  от начальной вершины start до каждой другой вершины в графе 
    vector<int> pred(V); // вектор размером V для хранения информации о предшествующих вершинах

    cout << "************** Алгоритм поиска кратчайшего пути Дейкстры **************" << endl;
    Deikstra(Matrica, V, start, shortest, pred); // вызываем алгоритм Дейкстры
    cout << "         Кратчайшие пути от вершины " << start + 1 << ":" << endl;
    for (int i = 0; i < V; ++i)
    {
        if (shortest[i] == infinity)
            cout << "до вершины " << i + 1 << ": Недостижима!" << endl;
        else
            cout << "до вершины " << i + 1 << ": " << shortest[i] << endl;
    }
    Print(start, pred);

    FloydWarshall(Matrica, V); // вызываем алгоритм Флойда-Уоршелла
    cout << endl;
    cout << "********** Алгоритм поиска кратчайшего пути Беллмана-Форда **********" << endl;
    BellmanFord(Matrica2, V, start, shortest, pred); // вызываем алгоритм Беллмана-Форда 
    cout << "         Кратчайшие пути от вершины " << start + 1 << ":" << endl;
    for (int i = 0; i < V; ++i)
    {
        if (shortest[i] == infinity)
            cout << "до вершины " << i + 1 << ": Недостижима!" << endl;
        else
            cout << "до вершины " << i + 1 << ": " << shortest[i] << endl;
    }
    Print(start, pred);

    vector<Edge> minTree; // вектор для хранения ребер остовного дерева
    Kruskala(info, V, minTree);
    cout << endl;
    cout << "********** Алгоритм Крускала **********" << endl;
    cout << "         Ребра, входящие в остовное дерево:" << endl;
    int Cost = 0;
    for (const auto& edge : minTree)  // вывод ребер остовного дерева
    {
        cout << edge.from << " -- " << edge.to << " : " << edge.weight << endl;
        Cost += edge.weight; // подсчет минимальной стоимости
    }
    cout << "Минимальная стоимость остовного дерева:" << Cost << endl;

    vector<int> parent(V, -1); // хранение родительских вершин для построения остовного дерева
    Prim(MatricaPrima, V, parent); // Вызываем алгоритм Прима
    cout << endl;
    cout << "************** Алгоритм Прима **************" << endl;
    cout << "         Ребра, входящие в остовное дерево:" << endl;
    int Cost2 = 0;
    for (int i = 1; i < V; ++i)
    {
        cout << parent[i] + 1 << " -- " << i + 1 << " : " << MatricaPrima[i][parent[i]] << endl;
        Cost2 += MatricaPrima[i][parent[i]];
    }
    cout << "Минимальная стоимость остовного дерева:" << Cost2 << endl;

    return 0;
}



