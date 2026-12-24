// CF: 2070B 2026-12-24T03:58:20Z OK 31ms 0KiB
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
    int n, x, k;
    cin >> n >> x >> k; // cmdsize, init, timewindow
    string s;
    cin >> s;
    for (int i = 0; i < n; i++)
    {
        x += (s[i] == 'L' ? -1 : +1);
        --k;
        if (!x)
            break;
    }
    int ans = 0;
    if (!x)
    {
        ans = 1;
        for (int i = 0; i < n; ++i)
        {
            x += (s[i] == 'L' ? -1 : +1);
            if (!x)
            {
                ans += k / (i + 1);
                break;
            }
        }
    }
    cout << ans << endl;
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