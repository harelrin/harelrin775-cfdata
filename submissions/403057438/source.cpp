// CF: 2036D 2026-12-21T11:35:40Z OK 62ms 10200KiB
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Point
{
    int x, y;
};

struct Layer
{
    int top, bottom;
    int left, right;
    vector<Point> path;
    string str;
};

int n, m;
vector<string> mp;
vector<Layer> layers;

void init()
{
    mp.clear();
    layers.clear();

    cin >> n >> m;
    mp.resize(n);

    for (int i = 0; i < n; i++)
        cin >> mp[i];

    int cnt = min(n, m) / 2;

    for (int i = 0; i < cnt; i++)
    {
        Layer temp;

        temp.top = i;
        temp.bottom = n - i - 1;
        temp.left = i;
        temp.right = m - i - 1;

        layers.push_back(temp);

        // cout << temp.top << ' ' << temp.bottom << ' ' << temp.left << ' ' << temp.right << '*' << endl;
    }
}

void getPath(Layer &a)
{
    int top = a.top;
    int bottom = a.bottom;
    int left = a.left;
    int right = a.right;

    a.path.clear();

    for (int j = left; j < right; j++)
    {
        Point p;
        p.x = top;
        p.y = j;
        a.path.push_back(p);
    }

    for (int i = top; i < bottom; i++)
    {
        Point p;
        p.x = i;
        p.y = right;
        a.path.push_back(p);
    }

    for (int j = right; j > left; j--)
    {
        Point p;
        p.x = bottom;
        p.y = j;
        a.path.push_back(p);
    }

    for (int i = bottom; i > top; i--)
    {
        Point p;
        p.x = i;
        p.y = left;
        a.path.push_back(p);
    }
}

void getString(Layer &a)
{
    a.str.clear();

    for (auto p : a.path)
    {
        a.str += mp[p.x][p.y];
    }
}

bool check(const string &s, int pos)
{
    string target = "1543";

    for (int i = 0; i < 4; i++)
    {
        if (s[pos + i] != target[i])
            return false;
    }

    return true;
}

int countTarget(const Layer &a)
{
    string s = a.str;
    int len = s.size();
    int cnt = 0;

    if (len < 4)
        return 0;

    for (int i = 0; i < 3; i++)
        s += s[i];

    for (int i = 0; i + 3 < (int)s.size(); i++)
    {
        if (s[i] != '1')
            continue;

        if (check(s, i))
        {
            cnt++;
            i += 3;
        }
    }

    return cnt;
}

void solve()
{
    init();

    int ans = 0;

    for (int i = 0; i < (int)layers.size(); i++)
    {
        getPath(layers[i]);
        getString(layers[i]);
    }

    for (auto &a : layers)
    {
        // cout << a.str << '*' << endl;
        int res = countTarget(a);

        if (res > 0)
            ans += res;
    }

    cout << ans << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}