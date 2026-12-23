// CF: 2304A 2026-12-23T05:43:04Z OK 31ms 0KiB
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
    int n;
    cin >> n;
    vector<int> arr(n);
    int mx_num = -1, mx_pos = 1, pos = 0;
    for (int &i : arr)
    {
        pos++;
        cin >> i;
        if (i > mx_num || (i >= mx_num && pos == n))
        {
            mx_num = i;
            mx_pos = pos;
        }
    }
    // cout << '*' << mx_pos << endl;

    if (mx_pos == 1 || mx_pos == n)
    {
        cout << mx_num - 1 << endl;
    }
    else
    {
        cout << mx_num - 2 << endl;
    }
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