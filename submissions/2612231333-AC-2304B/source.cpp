// CF: 2304B 2026-12-23T05:33:02Z OK 31ms 0KiB
#include <iostream>
#include <string>
#include <vector>
#define pii pair<int, int>
#define f first
#define s second
#define int long long

using namespace std;

void work()
{
    string s;
    cin >> s;
    if (s.back() == 'L')
    {
        cout << "-1" << endl;
        return;
    }
    reverse(s.begin(), s.end());
    int ans = 1;
    bool first = true;
    for (char c : s)
    {
        if (c == 'S')
        {
            ans += ans + 1;
        }
        else
        {
            ans += 1;
        }
    }

    cout << ans << endl;
}
signed main()
{
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    while (n--)
        work();
    return 0;
}