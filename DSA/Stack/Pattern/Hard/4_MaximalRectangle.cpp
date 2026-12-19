/*
LeetCode 2104 = https://leetcode.com/problems/largest-rectangle-in-histogram/
Date = 19-Dec-2022
RevisedDate = NA
R-Count = 1
Solution = Referanced

TOPICS:
#NSE #PSE #STACK
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long int lli;
typedef unsigned long long ull;

class Solution 
{
    private:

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

    int getLargestHistogram(vector<int> &vNSE, vector<int> &vPSE, vector<int> &heights)
    {
        int iMax = INT_MIN;
        for (int i=0; i<heights.size(); ++i)
        {
            int iCrntArea = ((vNSE[i] - vPSE[i]) - 1) * heights[i];
            iMax = max(iMax, iCrntArea);
        }
        return iMax;
    }



public:
    int maximalRectangle(vector<vector<char>>& matrix) 
    {
        int iRowCnt = matrix.size();
        int iColCnt = matrix[0].size();
        vector<vector<int>> vMatrix(iRowCnt, vector<int>(iColCnt));

        for (int i=0; i<iRowCnt; ++i)
        {
            for (int j=0; j<iColCnt; ++j)
            {
                vMatrix[i][j] = (matrix[i][j] == '0') ? 0 : ((i == 0) ? 1 : vMatrix[i-1][j]+1);
            }
        }

        int iMax = INT_MIN;
        for (int i=iRowCnt-1; i>=0; --i)
        {
            vector<int> vNSE = getNSE(vMatrix[i]);
            vector<int> vPSE = getPSE(vMatrix[i]);
            iMax = max(iMax, getLargestHistogram(vNSE, vPSE, vMatrix[i]));
        }

        return iMax;
    }
};