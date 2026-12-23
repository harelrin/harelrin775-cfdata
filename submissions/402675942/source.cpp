// CF: 1914C 2026-12-18T09:31:22Z OK 406ms 2800KiB
// start 5.12
#include <iostream>
#include <vector>
#include <string>
#define int long long

using namespace std;

void work()
{
    int n, k;
    cin >> n >> k;
    vector<int> t1(n), t2(n);
    for (int &i : t1)
        cin >> i;
    for (int &j : t2)
        cin >> j;

    vector<int> t1pre(n + 1);
    vector<int> t2max(n + 1);
    t2max[0] = t2[0];
    for (int i = 0; i < n; i++)
    {
        t1pre[i + 1] = t1pre[i] + t1[i];     // 0base
        t2max[i + 1] = max(t2max[i], t2[i]); // 0base
    }
    /*
    for (int i : t1pre) cout << i << '*';
    cout << endl;
    for (int i : t2max) cout << i << '^';
    cout << endl;
    */
    int maxsum = -1;
    for (int i = 1; i <= min(n, k); i++)
    { // enum segmentation size
        int thissum = t1pre[i];
        int max2 = t2max[i];
        thissum += (k - i) * max2;
        maxsum = max(maxsum, thissum);
        // cout << maxsum << '*' << max2 << '*' << k << '*' << i << endl;
    }
    cout << maxsum << endl;
}

signed main()
{
    int n;
    cin >> n;
    while (n--)
        work();
    return 0;
}