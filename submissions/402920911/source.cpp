// CF: 1560C 2026-12-20T09:42:21Z OK 46ms 0KiB
#include <iostream>
#include <unordered_map>
#define int long long
#define endl '\n'

using namespace std;

void work()
{
    int n;
    cin >> n;
    int layer = 1;
    while (n - layer * layer > 0)
    {
        layer++;
    }
    int remain = n - (layer - 1) * (layer - 1);

    int x, y;
    if (remain == layer)
    {
        x = layer, y = layer;
    }
    else if (remain > layer)
    {
        y = layer;
        x = 2 * layer - remain;
    }
    else if (remain < layer)
    {
        x = layer;
        y = remain;
    }

    cout << y << ' ' << x << endl;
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