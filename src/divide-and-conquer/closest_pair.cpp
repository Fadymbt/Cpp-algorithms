#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <cmath>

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

struct Point
{
    double x,y;
};

bool IsBeforeX(Point& a, Point& b)
{
    return a.x < b.x;
}

bool IsBeforeY(Point& a, Point& b)
{
    return a.y < b.y;
}

double dist(Point& a, Point& b)
{
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double minimum(double x, double y)
{
    if(x < y)
    {
        return x;
    }
    else
    {
        return y;
    }
}

// Sort the points p according to x before calling this function
double ClosestPair(Point* p, int n)
{
    if(n <= 3)
    {
        double min = 10000;
        for(int i = 0; i < n; ++i)
        {
            for(int j = i + 1; j < n; ++j)
            {
                if(dist(p[i], p[j]) < min)
                {
                    min = dist(p[i], p[j]);
                }
            }
        }
        return min;
    }

    int mid = n / 2;

    double leftDistance = ClosestPair(p, mid);
    double rightDistance = ClosestPair(p + mid, n - mid);
    double minDistance = minimum(leftDistance, rightDistance);

    Point* strip = new Point[n];
    int stripSize = 0;
    for (int i = 0; i < n; ++i)
    {
        if(abs(p[i].x - p[mid].x) < minDistance)
        {
            strip[stripSize] = p[i];
            stripSize++;
        }
    }

    MergeSort(strip, stripSize, IsBeforeY);
    double min = minDistance;
    for (int i = 0; i < stripSize; ++i)
    {
        for (int j = i + 1; j < stripSize; ++j)
        {
            if((strip[j].y - strip[i].y) >= min)
            {
                break;
            }
            if (dist(strip[i],strip[j]) < min)
            {
                min = dist(strip[i], strip[j]);
            }

        }

    }
    delete [] strip;
    return minimum(minDistance, min);

}

int main()
{
    Point* pointsArr;

    while(true)
    {
        int numberOfPoints;
        double closesPair;
        cin >> numberOfPoints;
        if(numberOfPoints == 0)
        {
            break;
        }
        pointsArr = new Point[numberOfPoints];
        for(int i = 0; i < numberOfPoints; i++) {
            double x, y;
            cin >> x;
            cin >> y;
            pointsArr[i].x = x;
            pointsArr[i].y = y;
        }
        MergeSort(pointsArr, numberOfPoints, IsBeforeX);

        closesPair = ClosestPair(pointsArr, numberOfPoints);
        if(closesPair < 10000)
        {
            cout << fixed << setprecision(4) << closesPair << endl;
        }
        else
        {
            cout << "INFINITY" << endl;
        }

        numberOfPoints = 0;
    }

    delete[] pointsArr;
    return 0;
}
