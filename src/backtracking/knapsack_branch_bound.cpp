#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>

using namespace std;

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

struct Obj
{
	int v;
	int w;
};

int n;       // number of objects (input)
Obj a[1000]; // objects (input)

bool IsBefore(Obj& a, Obj& b) // return true if unit value of a is greater than unit value of b
{
    if(((double)a.v / (double)a.w) > ((double)b.v / (double)b.w))
    {
        return true;
    }
    return false;
}

int best_val; // the best total value found until now

int Bound(int i, int w) // upper bound on the total value of items [i..n-1] that can fit in w
{
    int tempValue = 0;
    int tempWeight = 0;
    while(i < n && (tempWeight + a[i].w) <= w)
    {
        tempValue += a[i].v;
        tempWeight += a[i].w;
        if((tempWeight - a[i].w) == w)
        {
            return tempValue;
        }
        i++;
    }
    if(i < n && (tempWeight + a[i].w) > w) // add the part of the next item that still fits
    {
        tempValue -= (((double)tempWeight - (double)w)*((double)a[i].v / (double)a[i].w));
        return tempValue;
    }
    return tempValue;
}

void BackTrack(int i, int w, int cur_val) // starting from item i, remaining weight w, cur_value of objects[0..i-1]
{
    if(i == n)
    {
        if(cur_val > best_val)
        {
            best_val = cur_val;
        }

        return;
    }
    if((Bound(i , w) + cur_val) < best_val)
    {
        return;
    }
    if(a[i].w <= w)
    {
        BackTrack(i + 1, w - a[i].w, cur_val + a[i].v);
    }
    BackTrack(i + 1, w, cur_val);

}

int ComputeKnapsack(int N, int W) // solve knapsack of N objects and W weight
{
    best_val = 0;
    MergeSort(a, N, IsBefore);
    BackTrack(0, W, 0);
    return best_val;
}

void Compute()
{
    int numberOfTestCases;
    cin >> numberOfTestCases;
    for (int i = 0; i < numberOfTestCases; ++i)
    {
        cin >> n;
        for (int j = 0; j < n; ++j)
        {
            cin >> a[j].v;
            cin >> a[j].w;
        }
        int numberOfPeopleInGroup;
        cin >> numberOfPeopleInGroup;
        int maxFamilyValue = 0;
        for (int j = 0; j < numberOfPeopleInGroup; ++j)
        {
            int maxWeightPerPerson;
            cin >> maxWeightPerPerson;
            ComputeKnapsack(n, maxWeightPerPerson);
            maxFamilyValue += best_val;
        }
        cout << maxFamilyValue << endl;
    }
}

int main()
{
	Compute();
	return 0;
}
