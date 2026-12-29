#include<iostream>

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

template<class Value>
void Swap(Value &a, Value &b)
{
    Value t = a;
    a = b;
    b = t;
}

template<class elem>
struct Heap
{
    Array<elem> a;
    bool (*IsBefore)(int&, int&);

    void Initialize(bool (*_IsBefore)(int&, int&))
    {
        a.Initialize();
        IsBefore=_IsBefore;

    }

    void Destroy()
    {
        a.Destroy();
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
            ind = Parent(ind);
        }
    }

    void MoveDown(int ind)
    {
        bool k = false ;
        int count = 0 ;
        while(ind < a.n && count < a.n )
        {
            if(Child(ind) < a.n && (IsBefore(a[Child(ind)] , a[ind]) || (Child(ind) + 1 < a.n && IsBefore(a[Child(ind) + 1], a[ind]))))
            {
                if(Child(ind) + 1 < a.n && IsBefore(a[Child(ind) + 1] , a[Child(ind)]))
                {
                    Swap(a[Child(ind) + 1], a[ind]);
                    ind = Child(ind) + 1;
                    k = true ;
                }
                else
                {
                    Swap(a[Child(ind)], a[ind]);
                    ind = Child(ind);
                    k = true ;
                }
            }

            if(!k)
            {
                ind = Child(ind);
            }
            count ++ ;
        }
    }

    void Add(elem e)
    {
        a.AddLast(e);
        MoveUp(a.n - 1);
    }

    elem GetFirst()
    {
        return a[0];
    }

    elem RetrieveFirst()
    {
        elem temp = a[0];
        a[0] = a[a.n - 1];
        a.n--;
        MoveDown(0);
        return temp;
    }
};

bool IsBeforeInt(int& a, int& b)
{
    return a < b;
}

int main()
{
    int siz;
    Array<long long> costArr; // the total cost can be larger than an int
    costArr.Initialize();
    cin>>siz;
    while(siz !=0){
        Heap<int> h;
        h.Initialize(IsBeforeInt);
        int temp;
        for(int i = 0; i < siz; i++)
        {
            cin >> temp;
            h.Add(temp);
        }

        long long cost = 0;
        int sum = 0;
        for(int i = 0; i < siz - 1; i++)
        {
            int num1, num2;

            num1 = h.RetrieveFirst();
            num2 = h.RetrieveFirst();
            sum = num1 + num2;
            cost += sum;
            h.Add(sum);
        }

        costArr.AddLast(cost);
        h.Destroy();
        cin >> siz;
    }
    for(int i = 0; i < costArr.n; i++)
    {
        cout << costArr[i] << endl;
    }
    costArr.Destroy();
    return 0;
}
