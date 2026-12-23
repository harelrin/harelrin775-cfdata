// CF: 1914C 2026-12-18T09:27:50Z TIME_LIMIT_EXCEEDED 2500ms 0KiB
// start 5.12
#include <iostream>
#include <vector>
#include <string>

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

    int maxsum = -1;
    for (int i = 1; i <= min(n, k); i++)
    { // enum segmentation size
        int thissum = 0;
        int max2 = -1;
        for (int j = 0; j < i; j++)
        {
            thissum += t1[j];
            max2 = max(max2, t2[j]);
        }
        thissum += (k - i) * max2;
        maxsum = max(maxsum, thissum);
        // cout << maxsum << '*' << max2 << '*' << k << '*' << i << endl;
    }
    cout << maxsum << endl;
}

int main()
{
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    while (n--)
        work();
    return 0;
}