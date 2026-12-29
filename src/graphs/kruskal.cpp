#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>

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

struct DisjointSets
{
    int n;
    Array<int> parent;
    Array<int> num_nodes;

    void Initialize(int _n)
    {
        n = _n;
        parent.Initialize();
        num_nodes.Initialize();
        for(int i = 0; i < n; i++)
        {
            parent.AddLast(i);
            num_nodes.AddLast(1);
        }
    }
    void Destroy()
    {
        n -= n;
        parent.Destroy();
        num_nodes.Destroy();
    }
    int Find(int i)
    {
        while(parent[i] != i)
        {
            i = parent[i];
        }
        return i;
    }
    bool Union(int i, int j)
    {
        int a = Find(i), b = Find(j);
        if(a == b)
        {
            return false;
        }
        if(num_nodes[a] >= num_nodes[b])
        {
            parent[b] = a;
            num_nodes[a] += num_nodes[b];
        }
        else
        {
            parent[a] = b;
            num_nodes[b] += num_nodes[a];
        }
        return true;
    }
};

template<class Type>
void Merge(Type *a, int n, bool (*IsBefore)(Type &a, Type &b))
{
    int mid = n/2, i = 0, j = mid, k;
    Type* t = new Type[n];
    for(k = 0; k < n; k++)
    {
        if(j == n || (i < mid && IsBefore(a[i], a[j])))
        {
            t[k] = a[i];
            i++;
        }
        else
        {
            t[k] = a[j];
            j++;
        }
    }
    for(i = 0; i < n; i++)
    {
        a[i] = t[i];
    }
    delete[] t;
}

template<class Type>
void MergeSort(Type *a, int n, bool (*IsBefore)(Type &a, Type &b))
{
    int mid = n/2;
    if(n <= 1)
    {
        return;
    }

    MergeSort(a, mid, IsBefore);
    MergeSort(a + mid, n - mid, IsBefore);

    Merge(a, n, IsBefore);
}

struct Edge
{
    int u, v;
    int w;
};

bool IsBeforeEdge(Edge& a, Edge& b)
{
    return a.w < b.w;
}

int main()
{
    int m, n;
    cin >> m >> n;
    Edge* arr;
    Array<int> totalWeights;
    totalWeights.Initialize();
    while(m != 0 && n != 0)
    {
        arr = new Edge[n];
        for(int i = 0; i < n; i++)
        {
            Edge temp;
            cin >> temp.u >> temp.v >> temp.w;
            arr[i] = temp;
        }
        MergeSort(arr, n, IsBeforeEdge);

        DisjointSets ds;
        ds.Initialize(m);
        int weight = 0;
        for(int i = 0; i < n; i++)
        {
            weight += arr[i].w;
            if(ds.Union(arr[i].u, arr[i].v))
            {
                weight -= arr[i].w;
            }
        }

        totalWeights.AddLast(weight);
        ds.Destroy();
        delete[] arr;
        cin >> m >> n;
    }

    for(int i = 0; i < totalWeights.n; i++)
    {
        cout << totalWeights[i] << endl;
    }
    totalWeights.Destroy();

    return 0;
}
