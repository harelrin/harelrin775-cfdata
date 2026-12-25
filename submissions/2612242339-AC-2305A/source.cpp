// CF: 2305A 2026-12-24T15:39:30Z OK 31ms 0KiB
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#define int long long
using namespace std;

void init()
{
}

void work()
{
    int start, itv, l, r, times;
    cin >> start >> itv >> l >> r >> times;
    int ctr = 0;
    while (true)
    {
        if (start >= l && start <= r)
        {
            start = r + 1;
            continue;
        }
        else
        {
            ctr++;
        }

        if (ctr == times)
            break;
        start += itv;
    }
    cout << start << endl;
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