// CF: 1468C 2026-12-22T06:55:40Z OK 1437ms 46800KiB
#include <iostream>
#include <set>
#define pii pair<int, int>
#define f first
#define s second

using namespace std;

struct cmp
{
    bool operator()(const pii &a, const pii &b) const
    {
        if (a.f != b.f)
            return a.f < b.f;
        return a.s > b.s;
    }
};

set<pii> id_price;
set<pii, cmp> price_id;

void deb()
{
    cout << endl;
    for (auto a : id_price)
    {
        cout << '*' << a.f << ' ' << a.s << endl;
    }
    for (auto a : price_id)
    {
        cout << "**" << a.f << ' ' << a.s << endl;
    }
    cout << endl;
}

int main()
{
    int n;
    cin >> n;
    int id = 1;
    while (n--)
    {
        int cmd;
        cin >> cmd;
        if (cmd == 1)
        {
            int pri;
            cin >> pri;
            id_price.insert({id, pri});
            price_id.insert({pri, id});
            id++;
        }
        else if (cmd == 2)
        {
            pii a = *(id_price.begin());
            pii b = {a.s, a.f};
            cout << a.f << ' ';
            id_price.erase(a);
            price_id.erase(b);
        }
        else if (cmd == 3)
        {
            pii a = *(price_id.rbegin());
            pii b = {a.s, a.f};
            cout << a.s << ' ';
            price_id.erase(a);
            id_price.erase(b);
        }
    }
}