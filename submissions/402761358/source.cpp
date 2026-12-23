// CF: 158C 2026-12-19T02:38:15Z OK 62ms 3200KiB
// 9.38 start
// pause10.17 start 10.25
#include <iostream>
#include <string>

using namespace std;

string dir[100010]; // 0 root, 1 child_dir, 2....

int main()
{
    dir[0] = "";
    int n;
    cin >> n;
    int ptr = 0;
    while (n--)
    {
        string cmd;
        cin >> cmd;
        if (cmd == "pwd")
        {
            // cout << '/';
            for (int i = 0; i <= ptr; i++)
            {
                cout << dir[i] << '/';
            }
            cout << endl;
            // cerr << '*' << ptr << endl;
        }
        else if (cmd == "cd")
        {
            string tgt;
            cin >> tgt;
            string tmp;
            bool first = true;
            bool skipper = false;
            for (char c : tgt)
            {
                // cerr << tmp << endl;
                if (first)
                {
                    first = false;
                    if (c == '/')
                    {
                        ptr = 0;
                        continue;
                    }
                }
                if (skipper)
                {
                    skipper = false;
                    continue;
                }

                if (c == '/')
                {
                    if (tmp.empty())
                        continue;
                    dir[++ptr] = tmp;
                    // cerr << tmp << '*' << endl;
                    tmp = "";
                    continue;
                }

                if (c == '.')
                {
                    skipper = true;
                    if (ptr > 0)
                        ptr--;
                    continue;
                }

                tmp += c;
            }
            if (!tmp.empty())
                dir[++ptr] = tmp;
        }
    }
}