// CF: 978F 2026-12-20T07:29:50Z TIME_LIMIT_EXCEEDED 3000ms 138000KiB
#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

struct info
{
    int id;
    int pts;
    unordered_map<int, bool> q;
    int cnt;
};

int main()
{
    int ps, qs;
    cin >> ps >> qs;
    vector<info> alls(ps);
    int ctr = 0;
    for (auto &a : alls)
    {
        a.id = ctr++;
        cin >> a.pts;
    }

    while (qs--)
    {
        int a, b;
        cin >> a >> b;
        a--, b--;
        alls[a].q[b] = true;
        alls[b].q[a] = true;
    }

    sort(alls.begin(), alls.end(),
         [](auto a, auto b)
         {
             if (a.pts != b.pts)
                 return a.pts > b.pts;
             return a.id < b.id;
         });

    for (int i = 0; i < ps - 1; i++)
    {
        for (int j = i + 1; j < ps; j++)
        {
            if (alls[i].q[alls[j].id])
                continue;
            if (alls[i].pts != alls[j].pts)
                alls[i].cnt++;
        }
    }

    sort(alls.begin(), alls.end(), [](auto a, auto b) { return a.id < b.id; });
    for (auto a : alls)
        cout << a.cnt << ' ';
}