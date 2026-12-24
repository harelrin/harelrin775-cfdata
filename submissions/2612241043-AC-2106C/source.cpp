// CF: 2106C 2026-12-24T02:43:18Z OK 93ms 0KiB
#include <string>
#include <iostream>
#include <vector>
#define int long long
using namespace std;

void init()
{
}

void work()
{
    int size, k;
    cin >> size >> k;
    vector<int> arr_a(size), arr_b(size);
    int a_max = -1, a_min = 2 * 10e8;
    for (int &i : arr_a)
    {
        cin >> i;
        a_max = max(a_max, i);
        a_min = min(a_min, i);
    }
    for (int &i : arr_b)
        cin >> i;

    int blc = -1;
    for (int i = 0; i < size; i++)
    {
        if (arr_b[i] != -1)
        {
            blc = arr_b[i] + arr_a[i];
            break;
        }
    }
    // cout << blc << '*' << endl;
    bool ok = true;
    if (blc == -1)
    {
        cout << a_min + k - a_max + 1 << endl;
        return;
    }
    else
    {
        for (int i = 0; i < size; i++)
        {
            if (!ok)
                break;
            if (arr_b[i] == -1)
            {
                int tmp = blc - arr_a[i];
                if (tmp > k || tmp < 0)
                {
                    ok = false;
                }
            }
            else if (arr_b[i] + arr_a[i] != blc)
                ok = false;
        }
    }
    if (ok)
        cout << '1' << endl;
    else
        cout << '0' << endl;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    while (n--)
    {
        init();
        work();
    }
    return 0;
}