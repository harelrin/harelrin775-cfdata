// CF: 1914D 2026-12-23T03:41:06Z OK 93ms 0KiB
#include <iostream>
#include <vector>
#define pii pair<int, int>
#define f first
#define s second

using namespace std;

void work()
{
    int t;
    cin >> t;
    vector<vector<pii>> alls(3, vector<pii>(t));
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < t; j++)
        {
            int num;
            cin >> num;
            alls[i][j] = {num, j};
        }
    }
    sort(alls[0].begin(), alls[0].end(), [](pii &a, pii &b) { return a.first > b.first; });
    sort(alls[1].begin(), alls[1].end(), [](pii &a, pii &b) { return a.first > b.first; });
    sort(alls[2].begin(), alls[2].end(), [](pii &a, pii &b) { return a.first > b.first; });

    int maxx = -1;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                if (alls[0][i].s == alls[1][j].s || alls[1][j].s == alls[2][k].s ||
                    alls[0][i].s == alls[2][k].s)
                {
                    continue;
                }
                maxx = max(maxx, alls[0][i].f + alls[1][j].f + alls[2][k].f);
            }
        }
    }
    cout << maxx << endl;
    /*
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < t; j++){
            pii p = alls[i][j];
            cout << p.f << ',' << p.s << ' ';
        }
        cout << endl;
    }
    */
}
int main()
{
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    while (n--)
        work();
    return 0;
}