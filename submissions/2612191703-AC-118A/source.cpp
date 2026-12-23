// CF: 118A 2026-12-19T09:03:56Z OK 92ms 0KiB
#include <iostream>
#include <string>
#include <map>

using namespace std;

map<char, bool> dict = {{'e', true}, {'a', true}, {'i', true}, {'o', true}, {'u', true}, {'y', true}};

int main()
{
    string s;
    cin >> s;
    string tmp;
    for (char c : s)
    {
        c = tolower(c);
        if (dict[c])
        {
            continue;
        }
        else
        {
            tmp += '.';
            tmp += c;
        }
    }

    cout << tmp;
}