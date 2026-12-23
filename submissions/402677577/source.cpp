// CF: 4C 2026-12-18T09:50:51Z OK 936ms 9700KiB
#include <iostream>
#include <map>
#include <string>
// 5.43 start
using namespace std;

map<string, int> numcnt;
map<string, bool> rpt;

int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        if (!rpt[s])
        {
            cout << "OK" << endl;
            rpt[s] = true;
        }
        else
        {
            int n = ++numcnt[s];
            string tmp = to_string(n);
            s += tmp;
            cout << s << endl;
            rpt[s] = true;
        }
    }
}