// CF: 1914D 2026-12-23T03:33:45Z RUNTIME_ERROR 15ms 0KiB
#include <iostream>
#include <deque>
#include <algorithm>
#include <set>
#include <map>

using namespace std;

struct cust
{
    int id;
    int price;
};

deque<cust> alls;
map<int, int> rpt;
set<int> max_price;

void de()
{
    for (auto a : alls)
    {
        cout << '*' << a.id << ' ' << a.price << ' ';
    }
    cout << ' ';
}

int main()
{
    int q;
    cin >> q;
    int id = 1;
    while (q--)
    {
        int cmd;
        cin >> cmd;
        if (cmd == 1)
        {
            int price;
            cin >> price;
            alls.push_back({id++, price});
            max_price.insert(price);
            rpt[price]++;
        }
        else if (cmd == 2)
        {
            auto f = alls.front();
            cout << f.id << ' ';
            rpt[f.price]--;
            if (rpt[f.price] <= 0)
            {
                max_price.erase(f.price);
            }
            alls.pop_front();
        }
        else
        { // 3

            int max = *(max_price.rbegin());
            // cout << "***" << max << ' ';
            auto it = find_if(alls.begin(), alls.end(), [&](auto a) { return a.price == max; });
            cout << (*it).id << ' ';
            rpt[max]--;
            if (rpt[max] <= 0)
            {
                max_price.erase(max);
            }
            alls.erase(it);
        }
    }
}