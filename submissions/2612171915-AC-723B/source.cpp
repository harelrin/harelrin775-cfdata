// CF: 723B 2026-12-17T11:15:39Z OK 31ms 0KiB
#include <iostream>
#include <string>
// start 6.46
using namespace std;

int incnt = 0;
int outcnt = 0;
int l_size = 0;
string tmp;
string s;

void calc(string &tmp, bool in)
{
    if (tmp.empty())
        return;
    if (in)
        incnt++;
    if (!in)
    {
        outcnt++;
        l_size = max((int)tmp.size(), l_size);
    }
    tmp.clear();
    // cout << l_size << ' ' << tmp << endl;
}

int main()
{
    int size;
    cin >> size;
    string s;
    cin >> s;

    bool in = false;
    for (char c : s)
    {
        if (c == '_')
        {
            calc(tmp, in);
        }
        else if (c == '(')
        {
            calc(tmp, in);
            in = true;
        }
        else if (c == ')')
        {
            calc(tmp, in);
            in = false;
        }
        else
        {
            tmp += c;
        }
    }
    calc(tmp, in);
    cout << l_size << ' ' << incnt << endl;
}