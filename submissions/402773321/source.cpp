// CF: 681C 2026-12-19T05:51:44Z TIME_LIMIT_EXCEEDED 1000ms 0KiB
// start 10.59 pause 11.30
#include <iostream>
#include <string>
#include <vector>
#include <set>
#define endl '\n'

using namespace std;

multiset<int> arr;
vector<string> alls;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    while (n--)
    {
        string cmd;
        cin >> cmd;
        if (cmd == "insert")
        {
            int num;
            cin >> num;
            arr.insert(num);
            alls.push_back("insert " + to_string(num)); //
        }
        else if (cmd == "getMin")
        {
            int num;
            cin >> num;
            if (arr.empty() || *arr.begin() != num)
            { // invalid
                auto it = arr.find(num);
                if (it == arr.end())
                {
                    arr.insert(num);
                    alls.push_back("insert " + to_string(num)); //
                }
                while (*arr.begin() != num)
                {
                    alls.push_back("removeMin ");
                    arr.erase(arr.begin());
                }
            }
            alls.push_back("getMin " + to_string(num));
        }
        else if (cmd == "removeMin")
        {
            if (!alls.empty())
                arr.erase(arr.begin());
            else
                alls.push_back("insert " + to_string(0));
            alls.push_back("removeMin ");
        }
    }

    cout << alls.size() << endl;
    for (string s : alls)
    {
        cout << s << endl;
    }
}