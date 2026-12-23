// CF: 75B 2026-12-22T08:05:04Z OK 62ms 0KiB
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <set>
#define unmap unordered_map

using namespace std;

struct info
{
    string name;
    int score;
};

unmap<string, unmap<string, info>> dict;
set<string> all_name;

int main()
{
    string your_name;
    cin >> your_name;
    int n;
    cin >> n;
    while (n--)
    {
        string a, cmd, b;
        cin >> a >> cmd;
        if (cmd == "posted")
        {
            string tmp1, tmp2;
            cin >> tmp1 >> b >> tmp2;
            b.erase(b.end() - 1);
            b.erase(b.end() - 1);
            dict[a][b].score += 15;
            dict[b][a].score += 15;
            dict[a][b].name = b;
            dict[b][a].name = a;
            all_name.insert(a);
            all_name.insert(b);
        }
        else if (cmd == "commented")
        {
            string tmp1, tmp2;
            cin >> tmp1 >> b >> tmp2;
            b.erase(b.end() - 1);
            b.erase(b.end() - 1);
            dict[a][b].score += 10;
            dict[b][a].score += 10;
            dict[a][b].name = b;
            dict[b][a].name = a;
            all_name.insert(a);
            all_name.insert(b);
        }
        else if (cmd == "likes")
        {
            string tmp1;
            cin >> b >> tmp1;
            b.erase(b.end() - 1);
            b.erase(b.end() - 1);
            dict[a][b].score += 5;
            dict[b][a].score += 5;
            dict[a][b].name = b;
            dict[b][a].name = a;
            all_name.insert(a);
            all_name.insert(b);
        }
    }

    for (auto a : all_name)
    {
        dict[your_name][a].name = a;
    }

    vector<info> alls;
    for (auto a : dict[your_name])
    {
        alls.push_back(a.second);
    }

    sort(alls.begin(), alls.end(),
         [](auto a, auto b)
         {
             if (a.score != b.score)
                 return a.score > b.score;
             return a.name < b.name;
         });

    for (auto a : alls)
    {
        if (a.name == your_name)
            continue;
        cout << a.name << endl;
    }
}