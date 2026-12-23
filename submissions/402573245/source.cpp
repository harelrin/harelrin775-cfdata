// CF: 9A 2026-12-17T11:38:24Z WRONG_ANSWER 62ms 0KiB
#include <iostream>
// start 7.28

using namespace std;

int gcd(int a, int b)
{
    return (b == 0 ? a : gcd(b, a % b));
}

int main()
{
    int a, b;
    cin >> a >> b;
    int num = 6 - max(a - 1, b - 1);
    int den = 6;

    cout << num << ' ' << den << endl;

    int i = gcd(num, den);
    num /= i, den /= i;
    // cout << i << endl;
    cout << num << '/' << den;
}