#include "comparator.h"
#include "lcs.h"
using namespace std;

double similarity(const string& a, const string& b)
{
    int maxLen = max(a.size(), b.size());
    if(maxLen == 0) return 0.0;

    int lcs = lcsLength(a,b);
    return (double)lcs / maxLen * 100.0;
}
