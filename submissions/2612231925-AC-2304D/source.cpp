// CF: 2304D 2026-12-23T11:25:32Z OK 62ms 0KiB
#include <iostream>
#include <string>
#include <vector>
#define pii pair<int, int>
#define f first
#define s second
#define int long long

using namespace std;
// enum w pos, find o and l cnt in both sides

void work()
{
    int size, delt;
    cin >> size >> delt;
    string s;
    cin >> s;
    int mx_size = 0;
    int ocnt = 0;
    int lpos = -1;
    for (int i = size - 1; i >= 0; i--)
    {
        if (s[i] == 'l')
        {
            lpos = i;
            break; // get l maxpos;
        }
    }
    for (int i = 1; i < size - 1; i++)
    {
        bool w = false, l = false;
        int cost = 0;

        if (s[i] == 'w')
            w = true;
        if (s[i - 1] == 'o')
            ocnt++;
        if (i < lpos)
            l = true;

        cost += !w + !l;
        int len = ocnt + min(i - ocnt, delt - cost);
        if (delt - cost >= 0 && len > 0)
        {
            mx_size = max(mx_size, len + 2);
        }
    }
    cout << mx_size << endl;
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