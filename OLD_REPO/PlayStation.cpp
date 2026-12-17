#include <bits/stdc++.h>
using namespace std;
typedef long long int lli;
typedef unsigned long long ull;
    

class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) 
    {
        unordered_map<int, int> ump;
        stack<int> stk;
        for (int i=nums2.size()-1; i>=0; --i)
        {
            int iNGE = -1;
            if (!stk.empty())
            {
                if (nums2[stk.top()] > nums2[i])
                {
                    iNGE = stk.top();
                }
                else
                {
                    while (!stk.empty() && nums2[i] > nums2[stk.top()])                    
                    {
                        stk.pop();
                    }
                    iNGE = (stk.empty()) ? -1 : stk.top();
                }
            }
            ump.emplace(nums2[i], iNGE);
            stk.push(i);
        }

        vector<int> vRes(nums1.size());
        int i = 0;
        for (auto iVal:nums1)
        {
            vRes[i++] = (ump[iVal] == -1) ? -1 : nums2[ump[iVal]];
        }

        return vRes;
    }
};

/*
 
2 5 1 3
1  -1  3  -1


[6,5,4,3,2,1,7]

[1,3,5,2,4]

*/

int main() 
{
    Solution s;

    vector<int> v1 = {1,3,5,2,4};
    vector<int> v2 = {6,5,4,3,2,1,7};
    s.nextGreaterElement(v1, v2);
}