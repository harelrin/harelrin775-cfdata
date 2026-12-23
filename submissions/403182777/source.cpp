// CF: 1986B 2026-12-22T12:32:38Z TIME_LIMIT_EXCEEDED 2000ms 0KiB
#include <iostream>
#include <map>
#include <string>
#include <algorithm>
#include <vector>
#define int long long

using namespace std;

vector<vector<int>> mtx;
int dy[4] = {0, -1, 0, 1};
int dx[4] = {1, 0, -1, 0};

bool stabilize(int y_size, int x_size)
{
    bool ok = false;
    int minn = 10e8 + 5;
    int tgt_max = -1;
    int x, y;
    for (int i = 1; i <= y_size; i++)
    {
        for (int j = 1; j <= x_size; j++)
        {
            bool biggest = true;
            int this_y = i, this_x = j;
            if (mtx[i][j] == 0)
                continue;

            int sur_max = -1;
            for (int k = 0; k < 4; k++)
            {
                int tmp_y = this_y + dy[k];
                int tmp_x = this_x + dx[k];

                if (mtx[tmp_y][tmp_x] == 0)
                {
                    continue;
                }
                if (sur_max <= mtx[tmp_y][tmp_x])
                {
                    sur_max = mtx[tmp_y][tmp_x];
                }
                // cout << tmp_x << ' ' << tmp_y << '*' << endl;

                if (mtx[i][j] <= mtx[tmp_y][tmp_x])
                {
                    biggest = false;
                    // cout << mtx[i][j] << '*' << mtx[tmp_y][tmp_x] << '*' << endl;
                    break;
                }
            }

            if (biggest == true && minn > mtx[i][j])
            {
                minn = mtx[i][j];
                tgt_max = sur_max;
                x = j, y = i;
            }
        }
    }
    if (minn != 10e8 + 5)
    {
        ok = true;
        mtx[y][x] = tgt_max;
    }
    return ok;
}

void work()
{
    mtx.clear();
    int y_size, x_size;

    cin >> y_size >> x_size;
    mtx.resize(y_size + 2, vector<int>(x_size + 2));
    for (int i = 1; i <= y_size; i++)
        for (int j = 1; j <= x_size; j++)
            cin >> mtx[i][j];

    while (stabilize(y_size, x_size))
        ;

    for (int i = 1; i <= y_size; i++)
    {
        for (int j = 1; j <= x_size; j++)
        {
            cout << mtx[i][j] << ' ';
        }
        cout << endl;
    }
}

signed main()
{
    int n;
    cin >> n;
    while (n--)
    {
        work();
    }
    return 0;
}