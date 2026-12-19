/*
LeetCode 2104 = https://leetcode.com/problems/largest-rectangle-in-histogram/
Date = 18-Dec-2022
RevisedDate = NA
R-Count = 1
Solution = Referanced

TOPICS:
#Stack
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long int lli;
typedef unsigned long long ull;



class Solution 
{
    vector<int> getNSE(vector<int> &arr) //Next Smaller Element
    {
        int iSize = arr.size();
        stack<int> stk;
        stk.push(iSize-1);
        vector<int> vNSE(iSize, iSize); //initializing vector knowingly with size to hold calculations.
        int i = iSize - 2;
        while (i >= 0)
        {
            while (!stk.empty() && arr[stk.top()] >= arr[i])
            {
                stk.pop();
            }
            if (!stk.empty())
            {
                vNSE[i] = stk.top();
            }
            stk.push(i);
            --i;
        }
        return std::move(vNSE); //IMP!: This move is unncessary as modern C++ uses NRVO
    }

    vector<int> getPSE(vector<int> &arr) //Previous Smaller Element
    {
        int iSize = arr.size();
        stack<int> stk;
        stk.push(0);
        vector<int> vPSE(iSize, -1); //initializing vector knowingly with -1 to hold calculations.
        int i = 1;
        while (i < iSize)
        {
            while (!stk.empty() && arr[stk.top()] >= arr[i])
            {
                stk.pop();
            }
            if (!stk.empty())
            {
                vPSE[i] = stk.top();
            }
            stk.push(i);
            ++i;
        }
        return std::move(vPSE); //IMP!: This move is unncessary as modern C++ uses NRVO
    }

public:
    int largestRectangleArea(vector<int>& heights) 
    {
        int iMax = INT_MIN;
        vector<int> vNSE = getNSE(heights);
        vector<int> vPSE = getPSE(heights);

        for (int i=0; i<heights.size(); ++i)
        {
            int iCrntArea = ((vNSE[i] - vPSE[i]) - 1) * heights[i];
            iMax = max(iMax, iCrntArea);
        }
        return iMax;
    }
};