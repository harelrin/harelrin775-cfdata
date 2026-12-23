// CF: 1921C 2026-12-18T02:06:07Z OK 343ms 0KiB
#include <vector>
#include <iostream>
#define int long long

using namespace std;

void work()
{
    int msgcnt, init_charge, on_usage, turn_usage;
    cin >> msgcnt >> init_charge >> on_usage >> turn_usage;
    int prev = 0;
    int ctr = 0;
    int charge_used = 0;
    bool ok = true;
    for (int i = 0; i < msgcnt; i++)
    {
        // cout << "read" << ' ';
        int num;
        cin >> num;

        int no_off = on_usage * (num - prev);
        int off_on = turn_usage;
        charge_used += min(no_off, off_on);

        if (charge_used >= init_charge && ok)
        {
            cout << "no" << endl;
            ok = false;
        }
        prev = num;
    }
    if (ok)
        cout << "yes" << endl;
}

signed main()
{
    int n;
    cin >> n;
    while (n--)
        work();
    return 0;
}