// CF: 474B 2026-12-21T01:34:50Z TIME_LIMIT_EXCEEDED 1000ms 7800KiB
// start 9.27
#include <iostream>
#define int long long

using namespace std;

int pref[1000010];

signed main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int num;
        cin >> num;
        if (i == 0)
        {
            pref[i] = num;
        }
        else
        {
            pref[i] = pref[i - 1] + num;
        }
    }

    int m;
    cin >> m;
    while (m--)
    {
        int num;
        cin >> num;
        for (int i = 0; i < n; i++)
        {
            if (pref[i] >= num)
            {
                cout << i + 1 << endl;
                break;
            }
        }
    }
}