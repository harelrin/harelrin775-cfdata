// CF: 433B 2026-12-19T10:13:34Z OK 515ms 0KiB
#include <iostream>
#include <vector>
#include <algorithm>
#define int long long
#define endl '\n'

using namespace std;

signed main()
{
    int n;
    cin >> n;
    vector<int> alls(n);
    for (int &i : alls)
        cin >> i;
    auto sorted = alls;

    sort(sorted.begin(), sorted.end(), [](int a, int b) { return a < b; });

    // pref(alls, sorted) init ok
    vector<int> pref(n + 1);
    for (int i = 0; i < n; i++)
    {
        if (i == 0)
        {
            pref[0] = alls[0];
        }
        pref[i] = alls[i] + pref[i - 1];
    }

    vector<int> pref2(n + 1);
    for (int i = 0; i < n; i++)
    {
        if (i == 0)
        {
            pref2[0] = sorted[0];
        }
        pref2[i] = sorted[i] + pref2[i - 1];
    }

    int m;
    cin >> m;
    while (m--)
    {
        int cmd, l, r;
        cin >> cmd >> l >> r;
        l--, r--;
        if (cmd == 1)
        {
            cout << pref[r] - pref[l] + alls[l] << endl;
        }
        else if (cmd == 2)
        {
            cout << pref2[r] - pref2[l] + sorted[l] << endl;
        }
    }
}