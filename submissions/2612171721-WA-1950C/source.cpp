// CF: 1950C 2026-12-17T09:21:22Z WRONG_ANSWER 0ms 0KiB
// start 5.12
#include <iostream>
#include <vector>
#include <string>

using namespace std;

void work()
{
    int a, b;
    scanf("%d:%d", &a, &b);
    bool pm = false;
    if (a == 0)
    {
        a = 12;
    }
    if (a > 12)
    {
        a -= 12;
        pm = true;
    }
    printf("%02d:%02d ", a, b);
    cout << (pm ? "AM" : "PM") << endl;
}

int main()
{
    int n;
    cin >> n;
    while (n--)
        work();
    return 0;
}