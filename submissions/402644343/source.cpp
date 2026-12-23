// CF: 1676C 2026-12-18T02:44:39Z OK 46ms 0KiB
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

void work()
{
    int cnt, size;
    cin >> cnt >> size;
    vector<string> alls(cnt);
    int mindelta = 100010;
    int thisdelta = 0;
    for (auto &a : alls)
        cin >> a;
    for (int i = 0; i < cnt - 1; i++)
    {
        for (int j = i + 1; j < cnt; j++)
        {
            for (int k = 0; k < size; k++)
            {
                thisdelta += abs((int)alls[i][k] - (int)alls[j][k]);
            }
            mindelta = min(mindelta, thisdelta);
            thisdelta = 0;
        }
    }
    cout << mindelta << endl;
}

int main()
{
    int n;
    cin >> n;
    while (n--)
        work();
    return 0;
}