// CF: 1974B 2026-12-22T11:21:30Z OK 109ms 0KiB
#include <iostream>
#include <map>
#include <string>
#include <algorithm>

using namespace std;

void work()
{
    int size;
    cin >> size;
    string s;
    cin >> s;
    string tmp2 = s;
    sort(s.begin(), s.end());
    map<char, bool> rpt;
    string aux;
    for (char c : s)
    {
        if (!rpt[c])
        {
            aux += c;
            rpt[c] = true;
        }
    }
    map<char, char> dict;
    int asize = aux.size();
    for (int i = 0; i < asize; i++)
    {
        dict[aux[i]] = aux[asize - i - 1];
        // cout << aux[i] << ' ' << aux[asize - i - 1] << endl;
    }
    string ans;
    for (char c : tmp2)
        ans += dict[c];
    cout << ans << endl;
}

int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        work();
    }
    return 0;
}