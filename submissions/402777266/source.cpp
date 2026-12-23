// CF: 681C 2026-12-19T06:36:26Z OK 125ms 29600KiB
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
            if (arr.empty())
            {
                alls.push_back("insert " + to_string(num));
                arr.insert(num);
            }
            else if (*arr.begin() != num)
            {
                while (!arr.empty() && *(arr.begin()) < num)
                {
                    arr.erase(arr.begin());
                    alls.push_back("removeMin");
                }
                if (arr.empty() || *arr.begin() != num)
                {
                    alls.push_back("insert " + to_string(num));
                    arr.insert(num);
                }
            }
            alls.push_back("getMin " + to_string(num));
        }
        else if (cmd == "removeMin")
        {
            if (!arr.empty())
                arr.erase(arr.begin());
            else
                alls.push_back("insert " + to_string(0));
            alls.push_back("removeMin");
        }
    }

    cout << alls.size() << endl;
    for (string s : alls)
    {
        cout << s << endl;
    }
}