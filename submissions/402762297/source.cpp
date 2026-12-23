// CF: 1234B2 2026-12-19T02:56:14Z OK 406ms 19600KiB
#include <iostream>
#include <deque>
#include <unordered_map>

using namespace std;

unordered_map<string, bool> mp;
deque<string> screen;
// start 10.40
int main()
{
    int n, mx;
    cin >> n >> mx;
    while (n--)
    {
        string id;
        cin >> id;
        if (!mp[id])
        {
            if (screen.size() >= mx)
            {
                mp[screen.back()] = false;
                mp[id] = true;
                screen.push_front(id);
                screen.pop_back();
            }
            else
            {
                mp[id] = true;
                screen.push_front(id);
            }
        }
        else
        {
            continue;
        }
    }

    cout << max((int)screen.size(), min(n, mx)) << endl;
    for (auto a : screen)
    {
        cout << a << ' ';
    }
}