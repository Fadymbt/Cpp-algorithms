#include<cstdio>
#include<iostream>
#include <cstring>

using namespace std;

template<class value>
struct Array
{
    int n, sz;
    value* arr;

    void Initialize()
    {
        sz = 1;
        n = 0;
        arr = new value[sz];
    }

    void Destroy()
    {
        n -= n;
        delete[] arr;
    }

    void AddLast(value v)
    {
        if(n == sz)
        {
            value * new_arr = new value[sz*2];

            for(int i = 0; i < sz; i++)
            {
                new_arr[i] = arr[i];
            }

            delete [] arr;
            arr = new_arr;
            sz *= 2;
        }
        arr[n] = v;
        n++;
    }

    void RemoveLast()
    {
        n--;
    }

    value &operator[](int i)
    {
        return arr[i];
    }

    void Print()
    {
        for(int i = 0; i < n; i++)
        {
            cout << arr[i] << " ";
        }
        cout << endl ;
    }
};

struct Node
{
    Array<int> adj;

    void Initialize()
    {
        adj.Initialize();
    }
    void Destroy()
    {
        adj.Destroy();
    }
};

struct Graph
{
    int n;
    Node* nodes;

    void Initialize(int _n)
    {
        n = _n;
        nodes = new Node[n];
        for(int i = 0; i < n; i++)
        {
            nodes[i].Initialize();
        }

    }
    void Add(int nodeInd, int friendInd)
    {
        nodes[nodeInd].adj.AddLast(friendInd);
    }
    void Destroy()
    {
        for(int i = 0; i < n; i++)
        {
            nodes[i].Destroy();
        }
        delete[] nodes;
    }
    void Print()
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < nodes[i].adj.n; j++)
            {
                cout << nodes[i].adj[j] << "  ";
            }
            cout << endl;
        }
    }
};

template <class Type>
struct Queue
{
    int f, n;
    Type* elems;

    void Initialize(int size)
    {
        n = 0;
        f = 0;
        elems = new Type[size];
    }
    void Destroy()
    {
        f = 0;
        n = 0;
        delete[] elems;
    }
    void Add(Type t)
    {
        elems[n] = t;
        n++;
    }
    Type Pop()
    {
        Type temp;
        temp = elems[f];
        f++;
        return temp;
    }
    Type Peek()
    {
        return elems[f];
    }
    int Num()
    {
        return n - f;
    }
    void Print()
    {
        for(int i = f; i < n; i++)
        {
            cout << elems[i] << " ";
        }
        cout << endl ;
    }
};

void BFS(Graph& g, int s)
{
    Queue<int> q;
    q.Initialize(g.n); // every node is added to the queue at most once
    Array<int> arr;
    arr.Initialize();
    for(int i = 0; i < g.n; i++)
    {
        arr.AddLast(0);
    }
    int* vis = new int[g.n];
    int* dst = new int[g.n];
    int* pre = new int[g.n];
    memset(vis, 0, ((sizeof(int)) * g.n));
    memset(pre, -1, ((sizeof(int)) * g.n));
    for(int i = 0; i < g.n; i++)
    {
        dst[i] = g.n;
    }
    vis[s] = 1;
    dst[s] = 0;
    q.Add(s);
    while(q.Num())
    {
        int cur = q.Pop();
        for(int i = 0; i < g.nodes[cur].adj.n; i++)
        {
            int x = g.nodes[cur].adj[i];
            if(!vis[x])
            {
                vis[x] = 1;
                pre[x] = cur;
                arr[dst[cur]]++;
                dst[x] = dst[cur] + 1;
                q.Add(x);
            }
        }
    }
    // now we have the shortest distance to every node
    // in dst and the predecessor of every node in pre
    int max = arr[0];
    int num = 0;
    for(int i = 1; i < arr.n; i++)
    {
        if(arr[i] > max)
        {
            max = arr[i];
            num = i;
        }
    }
    if(max != 0)
    {
        cout << max << " " << num + 1;
    }
    else
    {
        cout << 0;
    }
    q.Destroy();
    arr.Destroy();
    delete[] vis;
    delete[] dst;
    delete[] pre;
    cout << endl;
}

int main()
{
    int graphSize;
    cin >> graphSize;
    Graph graph;
    graph.Initialize(graphSize);
    for(int i = 0; i < graphSize; i++)
    {
        int numOfFriends;
        cin >> numOfFriends;
        for(int j = 0; j < numOfFriends; j++)
        {
            int myFriend;
            cin >> myFriend;
            graph.Add(i, myFriend);
        }
    }

    int numOfNodes;
    cin >> numOfNodes;
    for(int i = 0; i < numOfNodes; i++)
    {
        int temp;
        cin >> temp;
        BFS(graph, temp);
    }

    graph.Destroy();

    return 0;
}
