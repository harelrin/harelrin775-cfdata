#include <iostream>
#include <vector>
#include <cmath>
#define int long long

using namespace std;

bool isprime(int i)
{
    for (int j = 2; j * j <= i; j++)
        if (i % j == 0)
            return false;
    return true;
}

signed main()
{
    int n;
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        int query;
        cin >> query;

        if (query % 4 == 2)
            cout << "no" << endl;
        else
            cout << "yes" << endl;
    }
}
// test