#include <cstdio>
#include <iostream>
#include <cmath>
#include <limits>
#include <iomanip>

using namespace std;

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
            cout<<arr[i]<<" ";
        }
        cout<<endl;
    }
};

struct Edge
{
    int		v;  // id of the adjacent node
    double	w;  // edge weight = distance between the two nodes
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

double sqrt(double v, int n = 100)
{
    double a = 0 , b = v , s;

    for(int i = 0;i < n; i++)
    {
        s = (a + b) / 2;
        if((s * s) < v)
        {
            a = s;
        }
        else
        {
            b=s;
        }
    }

    return s;
}

struct Coordinates
{
    int x, y;
};

int main()
{
    int  NumberOfStones;
    Graph myGraph;
    Array<Coordinates> coordinates;
    Array<int> set;
    Array<double> d;
    Array<int> p;
    Array<bool > v;
    Array<double > Output;
    Output.Initialize();


    while (true)
    {
        cin >> NumberOfStones;
        if(NumberOfStones == 0)
        {
            break;
        }

        set.Initialize();
        d.Initialize();
        p.Initialize();
        v.Initialize();
        myGraph.Initialize(NumberOfStones);
        coordinates.Initialize();
        for(int i = 0; i < NumberOfStones; i++)
        {
            Coordinates tempCoordinates;
            cin >> tempCoordinates.x >> tempCoordinates.y;
            coordinates.Addlast(tempCoordinates);
        }

        for (int i = 0; i < NumberOfStones; i++)
        {
            Edge tempEdge;
            for (int j = 0; j < NumberOfStones; j++)
            {
                if(i == j)
                {
                    continue;
                }
                else
                {
                    tempEdge.v = j;
                    tempEdge.w = sqrt(pow(coordinates[i].x - coordinates[j].x, 2) + pow(coordinates[i].y - coordinates[j].y, 2), 100);
                    myGraph.Add(i, tempEdge);
                }
            }
        }

        double infinity = numeric_limits<double>::max() - 1;
        for (int i = 0; i < NumberOfStones; i++)
        {
            d.Addlast(infinity);
            p.Addlast(0);
            v.Addlast(false);
        }

        int currentNode = 0;
        set.Addlast(0);
        d[0] = 0.0;
        p[0] = 0;
        v[0]=true;

        while ( currentNode != 1)
        {

            Array<Edge> distance;
            distance.Initialize();

            for (int i = 0; i < myGraph.nodes[currentNode].adj.n; i++)
            {

                if ( !v[myGraph.nodes[currentNode].adj[i].v] )
                {

                    if(d[myGraph.nodes[currentNode].adj[i].v] > myGraph.nodes[currentNode].adj[i].w)
                    {
                        d[myGraph.nodes[currentNode].adj[i].v] = myGraph.nodes[currentNode].adj[i].w;

                        p[myGraph.nodes[currentNode].adj[i].v] = currentNode;
                    }
                    Edge temp;
                    temp.v=myGraph.nodes[currentNode].adj[i].v;
                    temp.w=d[myGraph.nodes[currentNode].adj[i].v];
                    distance.Addlast(temp);
                }

            }
            double Min = distance[0].w;
            int MinIndex = distance[0].v;
            for (int j = 1; j <distance.n ; ++j)
            {
                if(distance[j].w < Min)
                {
                    Min = distance[j].w;
                    MinIndex = distance[j].v;
                }
            }

            currentNode = MinIndex;
            set.Addlast(currentNode);
            v[currentNode] = true;

            distance.Destroy();
        }


        double Max = d[currentNode];

        while (p[currentNode] != currentNode)
        {
            if(d[currentNode] > Max)
            {
                Max = d[currentNode];
            }

            currentNode = p[currentNode];
        }

        Output.Addlast(Max);

        coordinates.Destroy();
        myGraph.Destroy();
        d.Destroy();
        p.Destroy();
        v.Destroy();
        set.Destroy();
    }
    for (int l = 0; l <Output.n ; ++l)
    {
        cout<< "Scenario #" << l+1 << endl;
        cout<< "Frog Distance = " << fixed << setprecision(3) << Output[l] <<endl<<endl;
    }
    Output.Destroy();
    return 0;
}
