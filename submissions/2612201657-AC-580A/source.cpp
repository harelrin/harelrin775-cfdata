// CF: 580A 2026-12-20T08:57:42Z OK 187ms 0KiB
#include <iostream>
#include <vector>

using namespace std;

int main()
{
    int n;
    cin >> n;
    int ans = 1;
    int prev;
    int thisconsec = 1;
    for (int i = 0; i < n; i++)
    {
        int num;
        cin >> num;
        if (i == 0)
        {
            prev = num;
            continue;
        }
        if (num >= prev)
        {
            thisconsec++;
        }
        else
        {
            ans = max(thisconsec, ans);
            thisconsec = 1;
        }

        prev = num;
    }
    ans = max(thisconsec, ans);

    cout << ans << endl;
}