// CF: 1692D 2026-12-18T03:10:34Z OK 31ms 0KiB
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

map<int, bool> pal = {{0, true},    {70, true},   {140, true},  {210, true}, {280, true}, {350, true},
                      {601, true},  {671, true},  {741, true},  {811, true}, {881, true}, {951, true},
                      {1202, true}, {1272, true}, {1342, true}, {1412, true}};

void work()
{
    int hh, mm, period;
    scanf("%d:%d %d", &hh, &mm, &period);
    int orig_glb = hh * 60 + mm;
    int this_glb = orig_glb;
    this_glb += period;
    this_glb %= 1440;
    int pal_cnt = 0;
    if (pal[this_glb])
        pal_cnt++;
    while (orig_glb != this_glb)
    {
        this_glb += period;
        this_glb %= 1440;
        if (pal[this_glb])
            pal_cnt++;
    }
    cout << pal_cnt << endl;
}

int main()
{
    int n;
    cin >> n;
    while (n--)
        work();
    return 0;
}