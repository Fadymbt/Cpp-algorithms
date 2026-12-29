#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits.h>
#include <cmath>

using namespace std;

template<class Value>
void  Swap(Value &a, Value &b)
{
    Value t=a;
    a=b;
    b=t;
}

template<class Value>
struct Array
{
    int n, sz;
    Value *arr;

    void Initialize()
    {
        sz = 1;
        n = 0;
        arr = new Value[sz];
    }

    void Destroy()
    {
        n = 0;
        sz = 0;
        delete [] arr;
    }

    void Addlast(Value V)
    {
        if(n == sz)
        {
            sz *= 2;
            Value *new_array = new Value[sz];
            for(int i=0;i < n;i++)
            {
                new_array[i] = arr[i];
            }
            delete [] arr;
            arr = new_array;
        }
        arr[n] = V;
        n++;

    }

    void RemoveLast()
    {
        n--;
    }

    Value& operator [] (int i){ return arr[i]; }

    void Print()
    {
        for(int i = 0; i < n ; i++)
        {
            cout<<arr[i].v<<" "<< arr[i].w << endl;
        }

    }
};

template<class Elem>
struct Heap
{
    Array<int> pos; // pos[v]=i where a[i].v=v, otherwise pos[v]=-1
    Array<Elem> a;
    bool (*IsBefore)(Elem&, Elem&);

    void Initialize(bool (*_IsBefore)(Elem&, Elem&), int n) // n is required to allocate and initialize pos[]
    {
        pos.Initialize();
        a.Initialize();
        IsBefore=_IsBefore;
        for (int i = 0; i < n; ++i) {
            pos.Addlast(i);
        }
    }

    void Destroy()
    {
        a.Destroy();
        pos.Destroy();
    }

    int Child(int i)
    {
        return (2*(i))+1;
    }

    int Parent(int i)
    {
        return (i-1)/2;
    }

    void MoveUp(int ind)
    {
        while(IsBefore(a[ind], a[Parent(ind)]))
        {
            Swap(a[Parent(ind)], a[ind]);
            Swap(pos[a[Parent(ind)].v],pos[a[ind].v]);
            ind = Parent(ind);
        }
    }

    void MoveDown(int ind)
    {
        int child1 = Child(ind);
        int child2 = child1 + 1;
        int x = child1;
        if (x >= a.n)
            return;

        if (a.n > child2)
        {
            if (IsBefore(a[child2], a[child1]))
                x = child2;
        }
        if (IsBefore(a[x], a[ind]))
        {
            Swap(a[x], a[ind]);
            Swap(pos[a[x].v], pos[a[ind].v]);
            MoveDown(x);
        }

    }

    void Add(Elem e)
    {
        a.Addlast(e);
        MoveUp(a.n - 1);

    }

    Elem GetFirst()
    {
        return a[0];
    }

    Elem RetrieveFirst()
    {
        Elem temp = a[0];
        pos[a[a.n-1].v]=0;
        a[0] = a[a.n - 1];
        a.RemoveLast();
        MoveDown(0);
        return temp;

    }

};

struct Edge
{
    int		v;
    int		w;
};

struct Node
{
    Array<Edge> adj;
    void Initialize() {adj.Initialize();}
    void Destroy() {adj.Destroy();}
};

struct Graph
{
    int n;
    Node* nodes;
    void Initialize(int _n)
    {
        n=_n;
        nodes=new Node[n];
        for(int i=0;i<_n;i++) nodes[i].Initialize();
    }
    void Destroy()
    {
        for(int i=0;i<n;i++)
        {
            nodes[i].Destroy();
        }
        delete[] nodes;
    }
    void Add (int index , Edge adj)
    {
        nodes[index].adj.Addlast(adj);
    }
    void Print ()
    {
        for(int i = 0; i < n; i++)
        {
            cout << "node #" << i << " --> ";
            for(int j = 0; j < nodes[i].adj.n; j++)
            {
                cout << "V = " <<  nodes[i].adj[j].v << "   " << "W = " << nodes[i].adj[j].w << endl;
            }
            cout<<endl;
        }
    }
};

bool IsBefore(Edge& a, Edge& b)
{
    return a.w < b.w;
}

int main()
{

    Graph graph;
    Array<bool> v;
    Heap <Edge> heap;
    Array<int > Out;
    int numberOfCases, numberOfNodes, numberOfEdges, firstServer, secondServer;

    Out.Initialize();
    cin >> numberOfCases;

    for (int i = 0; i < numberOfCases; i++)
    {
        cin >> numberOfNodes >> numberOfEdges >> firstServer >> secondServer;
        v.Initialize();
        graph.Initialize(numberOfNodes);
        heap.Initialize(IsBefore, numberOfNodes);

        for (int i = 0; i < graph.n; i++)
        {
            Edge temp;
            temp.v = i;
            temp.w = INT_MAX;
            heap.Add(temp);
            v.Addlast(false);
        }

        for (int j = 0; j < numberOfEdges; ++j) {
            int nodeIndex;
            Edge Temp;
            cin >> nodeIndex >> Temp.v >> Temp.w;
            graph.Add(nodeIndex, Temp);
            Swap(nodeIndex,Temp.v);
            graph.Add(nodeIndex, Temp);
        }


        heap.a[firstServer].w = 0;
        heap.MoveUp(firstServer);
        Edge currentNode = heap.RetrieveFirst();
        v[firstServer] = true;
        int cost = -1;
        while(heap.a.n > 0)
        {
            if (currentNode.w == INT_MAX) { break; } // the rest of the nodes are unreachable
            for (int j = 0; j < graph.nodes[currentNode.v].adj.n ; j++)
            {

                if (v[graph.nodes[currentNode.v].adj[j].v]) { continue; }

                if (heap.a[heap.pos[graph.nodes[currentNode.v].adj[j].v]].w > graph.nodes[currentNode.v].adj[j].w + currentNode.w)
                {
                    heap.a[heap.pos[graph.nodes[currentNode.v].adj[j].v]].w = graph.nodes[currentNode.v].adj[j].w + currentNode.w;
                    heap.MoveUp(heap.pos[graph.nodes[currentNode.v].adj[j].v]);
                }
            }
            currentNode=heap.RetrieveFirst();
            v[currentNode.v]= true;
            if (currentNode.v == secondServer && currentNode.w != INT_MAX){
                cost = currentNode.w;
                break;
            }
        }
        if(firstServer==secondServer){cost=0;}
        Out.Addlast(cost);

        v.Destroy();
        graph.Destroy();
        heap.Destroy();
    }


    for (int l = 0; l <Out.n ; ++l)
    {
        if(Out[l]<=-1) {cout<< "Case #" << l+1 << ": unreachable" << endl;}
        else {cout<< "Case #" << l+1 << ": "<< Out[l] << endl;}
    }
    Out.Destroy();


    return 0;
}
