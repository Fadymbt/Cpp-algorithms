#include <cstdio>
#include <stdio.h>
#include <cstdlib>
#include <cstring>
#include <iostream>

using namespace std;

template<class value>
struct Array
{
    long long n, sz;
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

            for(long long i = 0; i < sz; i++)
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

    value &operator[](long long i)
    {
        return arr[i];
    }

    void Print()
    {
        for(long long i = 0; i < n; i++)
        {
            cout << arr[i] << " ";
        }
        cout << endl ;
    }
};

template<class Type>
void CountInvMerge(Type* a, long long n, bool (*IsBefore)(Type &a, Type &b), long long &num)
{
    long long mid = n / 2, i = 0, j = mid, k;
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
            num += mid - i;
        }
    }
    for(i = 0; i < n; i++)
    {
        a[i] = t[i];
    }
    delete[] t;
}

template<class Type>
void CountInv(Type* a, long long n, bool (*IsBefore)(Type &a, Type &b), long long &num)
{
    long long mid = n/2;
    if(n <= 1)
    {
        return;
    }

    CountInv(a, mid, IsBefore, num);
    CountInv(a+mid, n-mid, IsBefore, num);

    CountInvMerge(a, n, IsBefore, num);
}

template<class Type>
bool IsBeforeInt(Type &a, Type &b)
{
    return a < b;
}

int main()
{
    long long size, num = 0;
    int* arr = nullptr;
    Array<long long> outputs;
    outputs.Initialize();
    while(cin >> size && size != 0)
    {
        arr = new int[size];
        for (long long i = 0; i < size; i++)
        {
            long long temp;
            cin >> temp;
            arr[i] = temp;
        }

        CountInv(arr, size, IsBeforeInt, num);
        outputs.AddLast(num);
        delete[] arr;
        arr = nullptr;
        num = 0;
    }

    for (long long j = 0; j < outputs.n; j++)
    {
        cout << outputs[j] << endl;
    }

    outputs.Destroy();
}
