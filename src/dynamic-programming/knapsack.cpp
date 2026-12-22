#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>

using namespace std;

struct Obj
{
    int v; // value (price) of object
    int w; // weight of object
};

Obj a[1000];

int T1[1001][31];
int Knapsack1(int n, int w)
{
    if(n == 0)
    {
        return 0;
    }
    if (T1[n][w] >= 0)
    {
        return T1[n][w];
    }

    int ret = Knapsack1(n - 1 , w);
    int cv = a[n - 1].v ;
    int cw = a[n - 1].w;

    if(cw <= w)
    {
        int r = cv + Knapsack1(n - 1 , w - cw);
        if(r > ret)
        {
            ret = r;
        }
    }
    T1[n][w] = ret;

    return T1[n][w];
}

int ComputeKnapsack1(int N, int W) // Recursive - memoization - initialize T then call Knapsack1(N,W);
{
    int n = 0;
    int w = 0;

    while(n < 1001)
    {
        w = 0;
        while(w < 31)
        {
            T1[n][w] = -1;
            w++;
        }
        n++;
    }

    return Knapsack1(N, W);
}

int T2[1001][31];
int ComputeKnapsack2(int N, int W) // Bottom-up, do not save space
{
    for (int n = 0; n <= N; n++)
    {
        for (int w = 0; w <= W; w++)
        {
            if(n == 0)
            {
                T2[n][w] = 0 ;
                continue;
            }
            int ret = T2[n - 1][w] ;
            int cv = a[n - 1].v;
            int cw = a[n - 1].w;
            if(cw <= w)
            {
                int r = cv + T2[n - 1][w - cw];
                if(r > ret)
                {
                    ret = r ;
                }
            }
            T2[n][w]  = ret ;
        }
    }
    return T2[N][W];
}

int T3[2][31];
int ComputeKnapsack3(int N, int W) // Bottom-up, use two rows only
{
    int cur = 0;

    for (int n = 0; n <= N; n++)
    {
        for (int w = 0; w <= W; w++)
        {
            if(n == 0)
            {
                T3[cur][w] = 0 ;
                continue;
            }
            T3[cur][w] = T3[1 - cur][w];
            int cv = a[n - 1].v;
            int cw = a[n - 1].w;
            if(cw <= w)
            {
                int r = cv + T3[1 - cur][w - cw];
                if(r > T3[cur][w])
                {
                    T3[cur][w] = r;
                }
            }
        }
        cur = 1 - cur;
    }
    return T3[1 - cur][W];
}

int T4[31];
int ComputeKnapsack4(int N, int W) // Bottom-up, save maximum space
{
    for (int n = 0; n <= N; n++)
    {
        for (int w = W; w >= 0; w--)
        {
            if(n == 0)
            {
                T4[w] = 0 ;
                continue;
            }
            int ret = T4[w];
            int cv = a[n - 1].v;
            int cw = a[n - 1].w;
            if(cw <= w)
            {
                int r = cv + T4[w - cw];
                if(r > ret)
                {
                    ret = r;
                }
            }
            T4[w]  = ret;
        }
    }
    return T4[W];
}

int ComputeKnapsack(int N, int W) // Here we can choose the method
{
    return ComputeKnapsack1(N,W);
//    return ComputeKnapsack2(N,W);
//    return ComputeKnapsack3(N,W);
//    return ComputeKnapsack4(N,W);
}

void Compute() // Get input and call ComputeKnapsack() whenever needed
{
    int numberOfTestCases;
    int numberOfObjects;
    int priceOfObject;
    int weightOfObject;
    int numberOfPeopleInGroup;
    int maximalWeight;
    int sumValueForAllGroupMembers;

    cin >> numberOfTestCases;

    for (int i = 0; i < numberOfTestCases; i++)
    {
        cin >> numberOfObjects;
        for (int j = 0; j < numberOfObjects; j++)
        {
            Obj object;
            cin >> priceOfObject;
            cin >> weightOfObject;
            object.v = priceOfObject;
            object.w = weightOfObject;
            a[j] = object;
        }

        cin >> numberOfPeopleInGroup;
        sumValueForAllGroupMembers = 0;
        for (int j = 0; j < numberOfPeopleInGroup; j++)
        {
            cin >> maximalWeight;
            sumValueForAllGroupMembers += ComputeKnapsack(numberOfObjects, maximalWeight);
        }

        cout << sumValueForAllGroupMembers << endl;

    }
}

int main()
{
    Compute();
    return 0;
}
