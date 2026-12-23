// CF: 24B 2026-12-20T04:23:45Z WRONG_ANSWER 30ms 0KiB
// f1 champions
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <map>

using namespace std;

struct info
{
    string name;
    int pts;
    int standings[11];
};

int pts_ctr[15] = {25, 18, 15, 12, 10, 8, 6, 4, 2, 1};
map<string, info> dict;

int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        int ctr;
        cin >> ctr;
        for (int i = 0; i < ctr; i++)
        {
            string s;
            cin >> s;
            dict[s].name = s;
            dict[s].pts += pts_ctr[i];
            dict[s].standings[i]++;
        }
    }
    vector<info> alls;
    for (auto a : dict)
    {
        alls.push_back(a.second);
    }
    auto alls2 = alls;

    sort(alls.begin(), alls.end(),
         [](auto a, auto b)
         {
             if (a.pts != b.pts)
                 return a.pts > b.pts;
             for (int i = 0; i < 9; i++)
             {
                 if (a.standings[i] != b.standings[i])
                 {
                     return a.standings[i] > b.standings[i];
                 }
             }
             return a.standings[9] > b.standings[9];
         });

    cout << alls[0].name << ' ' << alls[0].pts << endl;

    sort(alls2.begin(), alls2.end(),
         [](auto a, auto b)
         {
             if (a.standings[0] != b.standings[0])
             {
                 return a.standings[0] > b.standings[0];
             }
             if (a.pts != b.pts)
             {
                 return a.pts > b.pts;
             }
             for (int i = 1; i < 9; i++)
             {
                 if (a.standings[i] != b.standings[i])
                 {
                     return a.standings[i] > b.standings[i];
                 }
             }
             return a.standings[9] < b.standings[9];
         });

    cout << alls2[0].name << ' ' << alls2[0].standings[0] << endl;
}
