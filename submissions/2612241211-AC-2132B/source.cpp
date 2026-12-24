// CF: 2132B 2026-12-24T04:11:49Z OK 46ms 0KiB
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
    int t;
    cin >> t;
    vector<int> ans;
    for (int i = 1; i < 18; i++)
    {
        int per = 1;
        for (int j = 0; j < i; j++)
        {
            per *= 10;
        }
        per++;
        // cout << per << endl;
        if (t % per == 0)
        {
            ans.push_back(t / per);
        }
    }

    cout << ans.size() << endl;
    if (!ans.empty())
    {
        sort(ans.begin(), ans.end());
        for (int i : ans)
            cout << i << ' ';
        cout << endl;
    }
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