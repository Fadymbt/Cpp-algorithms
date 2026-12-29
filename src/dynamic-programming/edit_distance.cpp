#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>

using namespace std;

char a[82];
char b[82];

int D[81][81]; // D[][] is the same for all versions (no memory reduction)

int s(int n, int m)
{
    if (a[n - 1] == b[m - 1])
    {
        return 0;
    }
    return 1;
}

int T1[81][81];
int EditDist1(int n, int m)
{
    if(n == 0 && m == 0)
    {
        return 0;
    }
    if (T1[n][m] > -1)
    {
        return T1[n][m];
    }

    int substituting = 100, deleting = 100, inserting = 100, minimum = 100;
    if(n != 0 && m != 0)
    {
        substituting = s(n,m) + EditDist1(n - 1, m - 1);
    }
    if(n != 0)
    {
        deleting = 1 + EditDist1(n - 1, m);
    }
    if(m != 0)
    {
        inserting = 1 + EditDist1(n, m - 1);
    }

    if(substituting < minimum)
    {
        minimum = substituting;
        D[n][m] = s(n,m);
    }
    if(deleting < minimum)
    {
        minimum = deleting;
        D[n][m] = 2;
    }
    if(inserting < minimum)
    {
        minimum = inserting;
        D[n][m] = 3;
    }
    T1[n][m] = minimum;
    return minimum;
}

int ComputeEditDist1(int N, int M) // Recursive - memoization - initialize T then call EditDist1(N,M);
{
    int n = 0;
    int m = 0;

    while(n < 81)
    {
        m = 0;
        while(m < 81)
        {
            T1[n][m] = -1;
            D[n][m] = -1;
            m++;
        }
        n++;
    }
    return EditDist1(N, M);
}

int T2[81][81];
int ComputeEditDist2(int N, int M) // Bottom-up, do not save space
{
    for (int n = 0; n <= N; n++)
    {
        for (int m = 0; m <= M; m++)
        {
            if (n == 0)
            {
                T2[n][m] = m;
                D[n][m] = 3;
                continue;
            }
            if (m == 0)
            {
                T2[n][m] = n;
                D[n][m] = 2;
                continue;
            }

            int substituting = 100, deleting = 100, inserting = 100, minimum = 100;
            if (n > 0 && m > 0)
            {
                substituting = s(n, m) + T2[n - 1][m - 1];
            }
            if (n > 0)
            {
                deleting = 1 + T2[n - 1][m];
            }
            if (m > 0)
            {
                inserting = 1 + T2[n][m - 1];
            }

            if (substituting < minimum)
            {
                minimum = substituting;
                D[n][m] = s(n, m);
            }
            if (deleting < minimum)
            {
                minimum = deleting;
                D[n][m] = 2;
            }
            if (inserting < minimum)
            {
                minimum = inserting;
                D[n][m] = 3;
            }
            T2[n][m] = minimum;
        }
    }
    return T2[N][M];
}

int T3[2][81];
int ComputeEditDist3(int N, int M) // Bottom-up, use two rows only
{
    int cur = 0;

    for (int n = 0; n <= N; n++)
    {
        for (int m = 0; m <= M; m++)
        {
            if (n == 0)
            {
                T3[cur][m] = m;
                D[n][m] = 3;
                continue;
            }
            if (m == 0)
            {
                T3[cur][m] = n;
                D[n][m] = 2;
                continue;
            }

            int substituting = 100, deleting = 100, inserting = 100, minimum = 100;
            if (n > 0 && m > 0)
            {
                substituting = s(n, m) + T3[1 - cur][m - 1];
            }
            if (n > 0)
            {
                deleting = 1 + T3[1 - cur][m];
            }
            if (m > 0)
            {
                inserting = 1 + T3[cur][m - 1];
            }

            if (substituting < minimum)
            {
                minimum = substituting;
                D[n][m] = s(n,m);
            }
            if (deleting < minimum)
            {
                minimum = deleting;
                D[n][m] = 2;
            }
            if (inserting < minimum)
            {
                minimum = inserting;
                D[n][m] = 3;
            }
            T3[cur][m] = minimum;
        }
        cur = 1 - cur;
    }
    return T3[1 - cur][M];
}

int T4[81];
int ComputeEditDist4(int N, int M) // Bottom-up, save maximum space
{
    int last;
    for (int n = 0; n <= N; n++)
    {
        last = 0;
        for (int m = 0; m <= M; m++)
        {
            if (n == 0)
            {
                last = T4[m];
                T4[m] = m;
                D[n][m] = 3;
                continue;
            }
            if (m == 0)
            {
                last = T4[m];
                T4[m] = n;
                D[n][m] = 2;
                continue;
            }

            int substituting = 100, deleting = 100, inserting = 100, minimum = 100;
            if (n > 0 && m > 0)
            {
                substituting = s(n, m) + last;
            }
            if (n > 0)
            {
                deleting = 1 + T4[m];
            }
            if (m > 0)
            {
                inserting = 1 + T4[m - 1];
            }

            if (substituting < minimum)
            {
                minimum = substituting;
                D[n][m] = s(n,m);
            }
            if (deleting < minimum)
            {
                minimum = deleting;
                D[n][m] = 2;
            }
            if (inserting < minimum)
            {
                minimum = inserting;
                D[n][m] = 3;
            }
            last = T4[m];
            T4[m] = minimum;
        }
    }
    return T4[M];
}

struct Oper
{
	int n,m;
	int oper;
};

Oper opers[81];

void EditDistSol(int N, int M) // Print the solution using D[][]
{
    int n = N;
    int m = M;
    int numberOfOperation = 0;
    int counter = 1;
    while(n > 0 || m > 0)
    {

        int d = D[n][m];
        opers[numberOfOperation].n = n;
        opers[numberOfOperation].m = m;
        opers[numberOfOperation].oper = d;

        if(opers[numberOfOperation].oper == 0 || opers[numberOfOperation].oper == 1)
        {
            if(opers[numberOfOperation].oper == 1)
            {
                numberOfOperation++;
            }
            m--;
            n--;
        }
        else if(opers[numberOfOperation].oper == 2)
        {
            n--;
            numberOfOperation++;
        }
        else if(opers[numberOfOperation].oper == 3)
        {
            m--;
            numberOfOperation++;
        }
    }

    for (int i = numberOfOperation - 1; i >= 0; --i)
    {
        if(opers[i].oper == 1)
        {
            cout << counter++ << " Replace " << opers[i].m << "," << b[opers[i].m - 1] << endl;
        }
        else if(opers[i].oper == 2)
        {
            cout << counter++ << " Delete " << opers[i].m + 1 << endl;
        }
        else if(opers[i].oper == 3)
        {
            cout << counter++ << " Insert " << opers[i].m << "," << b[opers[i].m - 1] << endl;
        }
    }
}

int ComputeEditDist(int N, int M) // Here we can choose the method
{
//	return ComputeEditDist1(N,M);
//	return ComputeEditDist2(N,M);
//	return ComputeEditDist3(N,M);
	return ComputeEditDist4(N,M);
}

// This function does not need any modification:
void Compute() // Get input and call ComputeEditDist() whenever needed
{

	int cas=0;
	while(true)
	{
		a[0] = 0;
        b[0] = 0;
		if(!fgets(a, 82, stdin))
        {
            break;
        }
        if(!fgets(b, 82, stdin))
        {
            break;
        }
		if(strlen(a) > 0 && a[strlen(a) - 1] == '\n') a[strlen(a) - 1]=0; // remove the new line, if there is one
		if(strlen(b) > 0 && b[strlen(b) - 1] == '\n') b[strlen(b) - 1]=0;
		if(cas) cout<<endl; // print an empty line between test cases
		int N = strlen(a), M = strlen(b);
		cout << ComputeEditDist(N,M) << endl;
		EditDistSol(N,M);
		cas++;
	}
}

int main()
{
	Compute();
}
