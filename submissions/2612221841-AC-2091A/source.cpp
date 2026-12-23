// CF: 2091A 2026-12-22T10:41:48Z OK 140ms 0KiB
#include <iostream>
#include <map>

using namespace std;

int allnum[10];

void work()
{
    for (int i = 0; i < 10; i++)
        allnum[i] = 0;
    int n;
    cin >> n;
    int ans = 0;
    bool breaker = false;
    for (int i = 0; i < n; i++)
    {
        int num;
        cin >> num;
        allnum[num]++;
        // for (int i = 0; i < 10; i++) cout << allnum[i] << ' ';
        // cout << endl;
        if (allnum[0] >= 3 && allnum[1] >= 1 && allnum[2] >= 2 && allnum[3] >= 1 && allnum[5] >= 1 &&
            !breaker)
        {
            ans = i + 1;
            breaker = true;
        }
    }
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