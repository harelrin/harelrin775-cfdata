// CF: 1950C 2026-12-17T10:43:49Z OK 46ms 0KiB
#include <iostream>
#include <string>
// 6:30 start
using namespace std;

void work()
{
    int a, b;
    scanf("%d:%d", &a, &b);
    bool pm = false;
    if (a >= 12 && b >= 0)
    {
        pm = true;
    }
    if (a == 0)
    {
        a = 12;
    }
    else if (a >= 1 && a <= 12)
        ;
    else if (a > 12)
    {
        a -= 12;
    }

    printf("%02d:%02d ", a, b);
    cout << (pm ? "PM" : "AM") << endl;
}

int main()
{
    int n;
    cin >> n;
    while (n--)
        work();
    return 0;
}