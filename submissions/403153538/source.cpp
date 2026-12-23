// CF: 75B 2026-12-22T07:29:37Z WRONG_ANSWER 30ms 0KiB
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#define unmap unordered_map

using namespace std;

struct info
{
    string name;
    int score;
};

unmap<string, info> dict;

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
            dict[a].score += 15;
            dict[a].name = a;
            dict[b].score += 15;
            dict[b].name = b;
        }
        else if (cmd == "commented")
        {
            string tmp1, tmp2;
            cin >> tmp1 >> b >> tmp2;
            b.erase(b.end() - 1);
            b.erase(b.end() - 1);
            dict[a].score += 10;
            dict[a].name = a;
            dict[b].score += 10;
            dict[b].name = b;
        }
        else if (cmd == "likes")
        {
            string tmp1;
            cin >> b >> tmp1;
            b.erase(b.end() - 1);
            b.erase(b.end() - 1);
            dict[a].score += 5;
            dict[a].name = a;
            dict[b].score += 5;
            dict[b].name += b;
        }
    }

    vector<info> alls;
    for (auto a : dict)
    {
        if (a.second.name == your_name)
            continue;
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
        cout << a.name << endl;
    }
}