// CF: 704A 2026-12-19T08:09:51Z WRONG_ANSWER 31ms 0KiB
// 3:45 new idea
#include <iostream>
#include <unordered_map>
#include <deque>
#include <vector>

using namespace std;

struct msg
{
    int id;
    bool read;
    int whose;
};

int main()
{
    int n, q;
    cin >> n >> q;
    unordered_map<int, msg> dict;
    vector<vector<int>> all_apps(n + 1);

    all_apps.resize(n);
    int id = 1;
    int ctr1 = 0;
    int msg_left = 0;
    int read_idptr = 1;
    for (int i = 1; i <= q; i++)
    {
        int cmd, num;
        cin >> cmd >> num;
        if (cmd == 1)
        {
            all_apps[num].push_back(id); // tag msg->app
            dict[id].whose = num;
            msg_left++;
            id++;
            ctr1++;
        }
        else if (cmd == 2)
        {
            for (int i : all_apps[num])
            {
                if (dict[i].read == false)
                    msg_left--;
                dict[i].read = true;
            }
        }
        else if (cmd == 3)
        {
            for (int i = read_idptr; i <= ctr1; i++)
            {
                if (dict[i].read == false)
                    msg_left--;
                dict[i].read = true;
            }
            read_idptr = max(read_idptr, ctr1);
            ctr1 = 0;
        }

        cout << msg_left << endl;
    }
}