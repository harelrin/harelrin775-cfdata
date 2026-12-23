// CF: 709A 2026-12-17T09:08:16Z OK 187ms 0KiB
// start 16.52
#include <iostream>
#include <vector>

using namespace std;

int main()
{
    int amount, size, cap;
    cin >> amount >> size >> cap;
    vector<int> alls(amount);
    for (int &i : alls)
        cin >> i;

    int now_waste = 0;
    int waste_clears = 0;
    for (int i : alls)
    {
        if (i > size)
            continue;
        now_waste += i;
        if (now_waste > cap)
        {
            now_waste = 0;
            waste_clears++;
        }
    }

    cout << waste_clears;
}