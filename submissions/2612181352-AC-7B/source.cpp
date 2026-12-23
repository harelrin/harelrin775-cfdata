// CF: 7B 2026-12-18T05:52:03Z OK 92ms 0KiB
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int used_tag = 1;

int main()
{
    int cmds, size;
    cin >> cmds >> size;
    vector<int> mem(size + 1); // storing memid for all bytes
    while (cmds--)
    {
        string cmd;
        cin >> cmd;
        if (cmd == "alloc")
        { // alloc ok
            int a_size;
            cin >> a_size;
            bool choosing = false;
            bool ok = false;
            int ptr = 0;
            int mem_got = 0;
            int start_chunk = -1;
            while (ptr < size)
            {
                // cerr << '*' << ptr << endl;
                if (mem[ptr] == 0 && choosing)
                {
                    mem_got++;
                    if (mem_got == a_size)
                    {
                        // tag all bytes
                        for (int i = start_chunk; i <= ptr; i++)
                        {
                            mem[i] = used_tag;
                        }
                        cout << used_tag << endl;
                        used_tag++;
                        ok = true;
                        break; // finalize
                    }
                }
                if (mem[ptr] == 0 && !choosing)
                {
                    // cerr << "enterchoose" << endl;
                    start_chunk = ptr;
                    mem_got = 1;
                    choosing = true;

                    if (a_size == 1)
                    {
                        mem[ptr] = used_tag;
                        cout << used_tag << endl;
                        used_tag++;
                        ok = true;
                        break;
                    }
                }
                if (mem[ptr] != 0)
                {
                    // cerr << "used" << endl;
                    choosing = false;
                    start_chunk = -1;
                    mem_got = 0;
                }

                ptr++;
            }
            if (!ok)
                cout << "NULL" << endl;
        }
        if (cmd == "erase")
        {
            int id;
            cin >> id;
            bool ok = false;
            for (int i = 0; i < size; i++)
            {
                if (mem[i] == id)
                {
                    ok = true;
                    mem[i] = 0;
                }
            }
            if (!ok || id == 0)
                cout << "ILLEGAL_ERASE_ARGUMENT" << endl;
        }
        if (cmd == "defragment")
        {
            vector<int> de_arr;
            for (int i : mem)
            {
                if (i != 0)
                    de_arr.push_back(i);
            }
            while (de_arr.size() < size)
            {
                de_arr.push_back(0);
            }
            // for (int i : de_arr) cerr << i << endl;
            mem = de_arr;
        }
    }
}