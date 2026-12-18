// start 10.15
#include <iostream>
#include <string>
#include <map>

using namespace std;

map<char, int> rpt, tgt;

int main()
{
    string s;
    getline(cin, s);
    string ss;
    getline(cin, ss);
    for (char c : s)
    {
        rpt[c]++;
    }
    for (char c : ss)
    {
        tgt[c]++;
    }
    bool ok = true;
    for (char c = 'a'; c <= 'z'; c++)
    {
        if (rpt[c] < tgt[c])
        {
            ok = false;
            break;
        }
    }
    for (char c = 'A'; c <= 'Z'; c++)
    {
        if (rpt[c] < tgt[c])
        {
            ok = false;
            break;
        }
    }
    cout << (ok ? "YES" : "NO") << endl;
}