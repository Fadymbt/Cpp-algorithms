#include <cstdio>
#include <iostream>
#include <limits>

using namespace std;

int p[11]; // the dimensions of matrices
int T[11][11]; // T[a][b]=the optimal number of multiplication of p[a]...p[b]
int D[11][11]; // D[a][b]=the decision (value of k) that gets T[a][b]

// Top down version
int MatChain(int a, int b) // Recursive, cost of multiplying the b-a matrices with indexes: a...b-1
{

    int k;
    if((a + 1) == b)
    {
        T[a][b] = 0;
        return 0;
    }
    if(T[a][b] >= 0)
    {
        return T[a][b];
    }

    T[a][b] = numeric_limits<int>::max();

    for ( k = a + 1; k < b; ++k)
    {
        int v = MatChain(a, k) + MatChain(k, b) + (p[a] * p[k] * p[b]);

        if(v < T[a][b] )
        {
            T[a][b] = v;
            D[a][b] = k;
        }
    }
    return T[a][b];

}

void MatChainTopDown(int n) // Initialize T then call MatChain(0,n)
{
    for (int i = 0; i < 11; ++i)
    {
        for (int j = 0; j < 11; ++j)
        {
            T[i][j] = -1;
        }
    }
    MatChain(0,n);
}

// BottomUp version
void MatChainBottomUp(int n)
{
    for (int s = 1; s <= n; ++s)
    {
        for (int i = 0; (i + s) <= n; ++i)
        {
            int j = i + s;

            if(s == 1)
            {
                T[i][j] = 0; // a single matrix needs no multiplications
                continue;
            }

            T[i][j] = numeric_limits<int>::max();

            for (int  k = i + 1; k < j; ++k)
            {
                int v = T[i][k] + T[k][j] + (p[i] * p[k] * p[j]);

                if(v < T[i][j])
                {
                    T[i][j] = v;
                    D[i][j] = k;
                }
            }
        }
    }
}

// Recursive to output the solution for both versions
void MatChainSol(int a, int b)
{
    if(a + 1 == b)
    {
        cout << "A" << b ;
        return;
    }
    int k = D[a][b];
    cout << "(" ;
    MatChainSol(a , k);
    cout << " x " ;
    MatChainSol(k , b);
    cout << ")" ;
}

void Compute()
{
    int numberOfMatrices, numberOfRows, numberOfColumns, caseNum;
    caseNum = 1;
    while (true)
    {
        cin >> numberOfMatrices;
        if ( numberOfMatrices == 0)
        {
            break;
        }
        for (int i = 0; i < numberOfMatrices; ++i)
        {
            cin >> numberOfRows >> numberOfColumns;
            p[i] = numberOfRows;
        }
        p[numberOfMatrices] = numberOfColumns;

        MatChainBottomUp(numberOfMatrices);
        cout << "Case " << caseNum++ << ": " ;
        MatChainSol(0, numberOfMatrices);
        cout<<endl;
    }

}

int main()
{
    Compute();
    return 0;
}
