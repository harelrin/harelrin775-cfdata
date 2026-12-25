// CF: 2305B 2026-12-24T16:13:45Z OK 46ms 0KiB
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#define int long long
using namespace std;

void init()
{
}

void work()
{
    int x, y;
    cin >> y >> x;
    struct info
    {
        string s;
        int cnt;
    };
    vector<info> alls(y);
    for (auto &a : alls)
    {
        cin >> a.s;
        int cnt = 0;
        for (char c : a.s)
        {
            if (c == '#')
                cnt++;
        }
        a.cnt = cnt;
    }
    sort(alls.begin(), alls.end(), [](auto a, auto b) { return a.cnt > b.cnt; });
    // for (auto a : alls) cout << a.s << ' ' << a.cnt << '*' << endl;

    map<int, bool> prev;
    for (int i = 0; i < x; i++)
        prev[i] = true;

    bool ok = true;
    for (auto a : alls)
    {
        map<int, bool> ths;
        for (int i = 0; i < x; i++)
        {
            if (a.s[i] == '#')
                ths[i] = true;
        }
        for (int i = 0; i < x; i++)
        {
            if (prev[i] == false && ths[i] == true)
            {
                ok = false;
            }
        }
        prev = ths;
    }

    cout << (ok ? "yes" : "no") << endl;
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