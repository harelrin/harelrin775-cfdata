// CF: 1986B 2026-12-23T01:58:35Z OK 421ms 0KiB
#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> mtx;
int dx[4] = {1, 0, -1, 0};
int dy[4] = {0, -1, 0, 1};

void work()
{
    mtx.clear();
    int n, m;
    cin >> n >> m;
    mtx.resize(n + 2, vector<int>(m + 2));
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            cin >> mtx[i][j];
        }
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {

            int this_x = j;
            int this_y = i;
            bool skip = false;
            int sur_max = -1;
            for (int k = 0; k < 4; k++)
            {
                int tmp_x = this_x + dx[k];
                int tmp_y = this_y + dy[k];
                if (mtx[tmp_y][tmp_x] != 0)
                {
                    if (mtx[this_y][this_x] <= mtx[tmp_y][tmp_x])
                    {
                        skip = true;
                        break;
                    }
                    else
                    {
                        sur_max = max(sur_max, mtx[tmp_y][tmp_x]);
                    }
                }
            }
            if (skip)
                continue;
            mtx[this_y][this_x] = sur_max;
        }
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            cout << mtx[i][j] << ' ';
        }
        cout << endl;
    }
}

int main()
{
    int n;
    cin >> n;
    while (n--)
        work();
    return 0;
}