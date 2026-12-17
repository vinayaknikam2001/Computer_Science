/*
TUF 300 = https://takeuforward.org/practice/dsa/next-greater-element---2?sidebar=0&tab=problem
Date = 17-Dec-2026
RevisedDate = NA
Solution = Self
TC = O(N)+O(2N) 
    1) To find max element inside the array.  
    2) To traverse the array and each elemnent through monotonic stack.
SC = O(N) 
    1) To store elemnts in monotonic stack.
*/


#include <bits/stdc++.h>
using namespace std;
typedef long long int lli;
typedef unsigned long long ull;

class Solution {
public:
    vector<int> nextGreaterElements(vector<int> &arr) 
    {
        int iSize = arr.size();
        auto it = std::max_element(arr.rbegin(), arr.rend());
        int iLastIdx = iSize - 1 - (it - arr.rbegin()); //Remember reverse iteration subtraction is automaitcally handeled by C++ no need of abs().

        int i = (iLastIdx == 0) ? (iSize - 1) : (iLastIdx - 1);
        vector<int> vRes (iSize, -1);
        stack<int> stk;
        stk.push(iLastIdx);
        while (i != iLastIdx)
        {
            while (!stk.empty() && arr[stk.top()] <= arr[i])
            {
                stk.pop();
            }
            if (!stk.empty())
            {
                vRes[i] = arr[stk.top()];
            }
            stk.push(i);
            i = (i == 0) ? (iSize - 1) : i - 1;
        }

        return vRes;    
    }
};