// CF: 2304C 2026-12-23T06:22:34Z OK 31ms 0KiB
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
    int n, tgt;
    cin >> n >> tgt;
    vector<int> arr(n);
    int avg = tgt / n;
    int sum = 0;
    for (int &i : arr)
    {
        i = avg++;
        sum += i;
    }
    int dif = sum - tgt;
    int al_min = dif / n;
    int rem = dif % n;
    for (int &i : arr)
    {
        i -= al_min;
        if (i <= 0)
        {
            cout << "-1" << endl;
            return;
        }
    }
    for (int i = 0; i < rem; i++)
    {
        arr[i]--;
        if (arr[i] <= 0)
        {
            cout << "-1" << endl;
            return;
        }
    }
    for (int i : arr)
    {
        cout << i << ' ';
    }
    cout << endl;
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