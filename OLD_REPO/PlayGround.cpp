#include <bits/stdc++.h>
using namespace std;
typedef long long int lli;
typedef unsigned long long ull;


class Solution 
{

private:

    vector<int> buildLPS(string str)
    {
        int iSize = str.size();
        vector<int> vLPS(iSize, 0);
        int i = 1, len = 0;
        while (i < iSize)
        {
            if (str[i] == str[len])
            {
                vLPS[i] = ++len;
            }
            else
            {
                len = (len != 0) ? vLPS[len-1] : 0;
            }
            ++i;
        }
        return std::move(vLPS);
    }

public:
    int strStr(string haystack, string needle) 
    {
        int iRes = -1;
        vector<int> vLPS = buildLPS(needle);
        int i = 0, j = 0 , iSize_H = haystack.size(), iSize_N = needle.size();

        while (j < iSize_H)
        {
            if (needle[i] == haystack[j])
            {
                ++i; ++j;
            }

            if (i == iSize_N)
            {
                iRes = j-iSize_N;
                break;
            }
            else if (i < iSize_H && needle[i] != haystack[j])
            {
                if (i != 0)
                {
                    i = vLPS[i-1];
                }
                else
                {
                    ++j;
                }
            }
        }
        return iRes;
    }
};


/*
a a b a a a c
0 1 0 1 2 1 0
*/
int main () 
{
    string ndl = "aabaaac", hst = "aabaaabaaac";
    Solution s;
    cout << s.strStr(hst, ndl);
    return 0;
}