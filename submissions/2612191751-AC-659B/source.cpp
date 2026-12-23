// CF: 659B 2026-12-19T09:51:25Z OK 328ms 6800KiB
#include <iostream>
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

struct info
{
    string name;
    int regid;
    int pts;
};

int main()
{
    int n, regions;
    cin >> n >> regions;
    vector<vector<info>> alls(regions);
    while (n--)
    {
        info a;
        cin >> a.name >> a.regid >> a.pts;
        alls[a.regid - 1].push_back(a);
    }

    for (auto a : alls)
    {
        sort(a.begin(), a.end(), [](auto a, auto b) { return a.pts > b.pts; });
        if ((int)a.size() == 2)
        {
            cout << a[0].name << ' ' << a[1].name << endl;
        }
        else
        {
            if (a[0].pts == a[1].pts && a[1].pts != a[2].pts)
            {
                cout << a[0].name << ' ' << a[1].name << endl;
                // ok
            }
            else if (a[0].pts != a[1].pts && a[1].pts != a[2].pts)
            {
                cout << a[0].name << ' ' << a[1].name << endl;
                // ok
            }
            else
            {
                cout << '?' << endl;
                // no
            }
        }
    }
}