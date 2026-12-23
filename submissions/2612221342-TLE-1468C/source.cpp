// CF: 1468C 2026-12-22T05:42:29Z TIME_LIMIT_EXCEEDED 5000ms 0KiB
#include <iostream>
#include <deque>
#include <algorithm>

using namespace std;

struct cust
{
    int id;
    int price;
};

deque<cust> alls;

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
            ;
        }
        else if (cmd == 2)
        {
            cout << alls.front().id << ' ';
            alls.pop_front();

            ;
        }
        else
        { // 3
            auto tmp = alls;
            sort(tmp.begin(), tmp.end(),
                 [&](auto a, auto b)
                 {
                     if (a.price != b.price)
                         return a.price > b.price;
                     return a.id < b.id;
                 });
            int max = tmp.front().price;
            // cout << "***" << max << ' ';
            auto it = find_if(alls.begin(), alls.end(), [&](auto a) { return a.price == max; });
            cout << (*it).id << ' ';
            alls.erase(it);
            ;
        }
    }
}