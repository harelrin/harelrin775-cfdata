// CF: 1520B 2026-12-17T12:08:05Z OK 62ms 0KiB
#include <iostream>
#include <string>
#define int long long
// start 7.44
using namespace std;

signed main()
{
    int n;
    cin >> n;
    while (n--)
    {
        int k;
        cin >> k;
        int ans = 0;
        string tmp = to_string(k);
        int s = tmp.size();
        if (s == 1)
        {
            ans = 0 + k;
        }
        else if (s == 2)
        {
            ans = 9 + k / 11;
        }
        else if (s == 3)
        {
            ans = 9 * 2 + k / 111;
        }
        else if (s == 4)
        {
            ans = 9 * 3 + k / 1111;
        }
        else if (s == 5)
        {
            ans = 9 * 4 + k / 11111;
        }
        else if (s == 6)
        {
            ans = 9 * 5 + k / 111111;
        }
        else if (s == 7)
        {
            ans = 9 * 6 + k / 1111111;
        }
        else if (s == 8)
        {
            ans = 9 * 7 + k / 11111111;
        }
        else if (s == 9)
        {
            ans = 9 * 8 + k / 111111111;
        }
        else if (s == 10)
        {
            ans = 9 * 9 + k / 1111111111;
        }

        cout << ans << endl;
    }
}