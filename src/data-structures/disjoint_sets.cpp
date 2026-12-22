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
            parent.AddLast(i + 1);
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
        while(parent[i - 1] != i)
        {
            i = parent[i - 1];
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
        if(num_nodes[a-1] >= num_nodes[b-1])
        {
            parent[b-1] = a;
            num_nodes[a-1] += num_nodes[b-1];
        }
        else
        {
            parent[a - 1] = b;
            num_nodes[b-1] += num_nodes[a-1];
        }
        return true;
    }
};

int main()
{
    int numberOfTests;
    DisjointSets ds;
    Array<int> arr;
    arr.Initialize();
    cin >> numberOfTests;
    for(int i = 0; i < numberOfTests; i++)
    {
        int numOfCitizens , numOfPairs;
        cin >> numOfCitizens ;
        cin >> numOfPairs;
        ds.Initialize(numOfCitizens);
//        ds.num_nodes.Print();
//        ds.parent.Print();
//        cout << endl << endl;
        for(int i = 0; i < numOfPairs; i++)
        {
            int num1,num2;
            cin >> num1;
            cin >> num2;
            ds.Union(num1, num2);
//            ds.num_nodes.Print();
//            ds.parent.Print();
//            cout << endl;
        }
        int max = ds.num_nodes[0];
        for(int j = 1; j < ds.num_nodes.n; j++)
        {
            if( ds.num_nodes[j]> max)
            {
                max = ds.num_nodes[j];
            }
        }
        arr.AddLast(max);
    }
    for(int i = 0; i < arr.n; i++)
    {
        cout << arr[i] << endl;
    }
    ds.Destroy();
    arr.Destroy();
    return 0;
}



//n = 7
//numbers 1 2 3 4 5 6 7
//parents 0 1 2 3 4 5 6
//rank    0 0 0 0 0 0 0

//Union (0,2)
//n = 7
//numbers 1 2 3 4 5 6 7
//parents 0 1 0 3 4 5 6
//rank    1 0 0 0 0 0 0

//Union
//n = 7
//numbers 1 2 3 4 5 6 7
//parents 0 1 0 3 4 5 6
//rank    1 0 0 0 0 0 0