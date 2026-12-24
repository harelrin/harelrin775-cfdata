// CF: 2132A 2026-12-24T01:49:49Z OK 31ms 0KiB
#include <string>
#include <iostream>

using namespace std;

void init()
{
}

void work()
{
    int orig_size;
    cin >> orig_size;
    string orig;
    cin >> orig;
    int tgt_size;
    cin >> tgt_size;
    string tgt;
    cin >> tgt;
    string cmd;
    cin >> cmd;

    string ans = orig;
    for (int i = 0; i < tgt_size; i++)
    {
        if (cmd[i] == 'D')
        {
            ans = ans + tgt[i];
        }
        else
        {
            ans = tgt[i] + ans;
        }
    }

    cout << ans << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    while (n--)
    {
        init();
        work();
    }
    return 0;
}