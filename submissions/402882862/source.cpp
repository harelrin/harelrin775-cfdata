// CF: 20A 2026-12-20T02:09:16Z OK 62ms 0KiB
// start 9.57
#include <iostream>
#include <string>

using namespace std;

int main()
{
    string s;
    cin >> s;
    string tmp;

    bool slashed = false;
    for (char c : s)
    {
        if (c == '/' && !slashed)
        {
            slashed = true;
            tmp += c;
            continue;
            cout << "e" << endl;
        }
        else if (c != '/')
        {
            slashed = false;
        }
        else if (c == '/' && slashed)
        {
            continue;
        }
        tmp += c;
    }

    if (tmp.front() != '/')
    {
        tmp = '/' + tmp;
    }
    if (tmp.size() > 1 && tmp.back() == '/')
    {
        tmp.erase(tmp.end() - 1);
    }

    cout << tmp << endl;
}