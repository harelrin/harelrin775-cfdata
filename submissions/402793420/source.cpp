// CF: 16B 2026-12-19T09:18:56Z OK 124ms 0KiB
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> alls(m);
    for (auto &a : alls)
    {
        cin >> a.first >> a.second;
    }

    sort(alls.begin(), alls.end(),
         [](auto a, auto b)
         {
             if (a.second != b.second)
                 return a.second > b.second;
             return a.first < b.first;
         });

    int sum = 0;
    for (auto a : alls)
    {
        if (n >= a.first)
        {
            n -= a.first;
            sum += a.first * a.second;
        }
        else
        {
            sum += n * a.second;
            break;
        }
    }
    cout << sum;
}