// CF: 1676E 2026-12-20T09:57:27Z TIME_LIMIT_EXCEEDED 3500ms 0KiB
#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

void work()
{
    int n, q;
    cin >> n >> q;
    vector<int> arr(n);
    for (int &i : arr)
        cin >> i;
    sort(arr.begin(), arr.end(), [](int a, int b) { return a > b; });
    vector<int> pref_sum(n);
    for (int i = 0; i < n; i++)
    {
        if (i == 0)
        {
            pref_sum[0] = arr[0];
            continue;
        }
        pref_sum[i] = pref_sum[i - 1] + arr[i];
    }
    while (q--)
    {
        int num;
        cin >> num;
        bool ok = false;
        for (int i = 0; i < n; i++)
        {
            if (num <= pref_sum[i])
            {
                cout << i + 1 << endl;
                ok = true;
                break;
            }
        }
        if (!ok)
            cout << "-1" << endl;
    }
}

int main()
{
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    while (n--)
    {
        work();
    }
    return 0;
}