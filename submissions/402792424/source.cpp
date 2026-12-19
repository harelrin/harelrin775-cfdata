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