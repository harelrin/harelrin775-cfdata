// CF: 9A 2026-12-17T11:43:24Z OK 92ms 0KiB
#include <iostream>
// start 7.28

using namespace std;

string ans[6] = {"1/6", "1/3", "1/2", "2/3", "5/6", "1/1"};

int main()
{
    int a, b;
    cin >> a >> b;
    int num = 6 - max(a - 1, b - 1);

    cout << ans[num - 1];
}