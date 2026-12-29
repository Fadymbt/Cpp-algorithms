#include <iostream>

using namespace std;

#define MAX_QUEENS 15

// Dancing Links:
int F[MAX_QUEENS + 1]; // head=F[0], elements are indexed from 1 to n, F[n]=0
int B[MAX_QUEENS + 1]; // B[0]=n, B[1]=0
void Remove(int i) {F[B[i]] = F[i]; B[F[i]] = B[i];}
void Restore(int i) {B[F[i]] = i; F[B[i]] = i;}
void InitDancingLinks(int n)
{
    int i;
    for(i = 0; i < n; i++) F[i] = i + 1;
    F[n] = 0;
    for(i = n; i > 0; i--) B[i] = i - 1;
    B[0] = n;
}

bool fdiag_taken[29];
bool bdiag_taken[29];
bool bad_squares[15][15]; // true where a queen may be placed ('.'), false where it may not ('*')
bool col_taken[15];
int num_sols;
int number;

void Backtrack(int r)
{
    if(r == number)
    {
        num_sols++;
        return;
    }
    for (int c = F[0]; c != 0; c = F[c])
    {
        if(!fdiag_taken[r - (c - 1) + (number - 1)] && !bdiag_taken[r + (c - 1)] && bad_squares[r][(c - 1)])
        {

            fdiag_taken[r - (c - 1) + (number - 1)] = true;
            bdiag_taken[r + (c - 1)] = true;
            Remove(c);

            Backtrack(r + 1);

            Restore(c);
            fdiag_taken[r - (c - 1) + (number - 1)] = false;
            bdiag_taken[r + (c - 1)] = false;

        }
    }
}

void Backtrack1(int r)
{
    if(r == number)
    {
        num_sols++;
        return;
    }
    for (int c = 0; c < number; ++c)
    {
        if(!col_taken[c] && !fdiag_taken[r - c + (number - 1)] && !bdiag_taken[r + c] && bad_squares[r][c])
        {
            col_taken[c] = true;
            fdiag_taken[r - c + (number - 1)] = true;
            bdiag_taken[r + c] = true;
            Backtrack1(r + 1);
            col_taken[c] = false;
            fdiag_taken[r - c + (number - 1)] = false;
            bdiag_taken[r + c] = false;
        }

    }
}

void initialize()
{
    num_sols = 0;
    for (int i = 0; i < 29; ++i)
    {
        fdiag_taken[i] = false;
        bdiag_taken[i] = false;
    }
    InitDancingLinks(number);
    Backtrack(0);

}

void initialize1()
{
    num_sols = 0;
    for (int i = 0; i < 29; ++i)
    {
        fdiag_taken[i] = false;
        bdiag_taken[i] = false;
    }
    for (int i = 0; i < 15; ++i)
    {
        col_taken[i] = false;
    }
    Backtrack1(0);
}

void ComputeCore()
{
    initialize();
//    initialize1();
}

void Compute() // get input and then call ComputeCore(); then print output
{
    int counter = 1;
    while(true)
    {
        cin >> number;
        if(number == 0)
        {
            break;
        }
        for (int i = 0; i < number; ++i)
        {
            for (int j = 0; j < number; ++j)
            {
                char myChar;
                cin >> myChar;
                if(myChar == '.')
                {
                    bad_squares[i][j] = true;
                }
                else
                {
                    bad_squares[i][j] = false;
                }

            }
        }
        ComputeCore();

        cout << "Case " << counter << ": " << num_sols << endl;
        counter++;

    }
}

int main()
{
    Compute();
    return 0;
}
