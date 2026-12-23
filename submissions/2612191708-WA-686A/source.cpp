// CF: 686A 2026-12-19T09:08:26Z WRONG_ANSWER 15ms 0KiB
#include <iostream>

using namespace std;

int main()
{
    int n, sum;
    cin >> n >> sum;
    int kid = 0;
    while (n--)
    {
        char c;
        int i;
        cin >> c >> i;
        if (c == '-')
        {
            if (sum - i < 0)
            {
                kid++;
            }
            else
            {
                sum -= i;
            }
        }
        else if (c == '+')
        {
            sum += i;
        }
    }

    cout << sum << ' ' << kid;
}