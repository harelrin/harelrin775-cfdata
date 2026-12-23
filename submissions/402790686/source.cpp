// CF: 686A 2026-12-19T08:51:58Z WRONG_ANSWER 15ms 0KiB
#include <iostream>
// start 16.44

using namespace std;

int main()
{
    int n, x;
    cin >> n >> x;
    int left = x, child = 0;
    while (n--)
    {
        char cmd;
        int num;
        cin >> cmd >> num;
        if (cmd == '-')
        {
            if (left - num >= 0)
            {
                left -= num;
            }
            else
            {
                child++;
            }
        }
        else if (cmd == '+')
        {
            left += num;
        }
        // cerr << '*' << left << ' ' << child << endl;
    }

    cout << left << ' ' << child;
}