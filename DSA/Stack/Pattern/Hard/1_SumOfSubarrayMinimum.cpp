/*
LeetCode 42 = https://leetcode.com/problems/trapping-rain-water/
Date = 17-Nov-2022
RevisedDate = NA
R-Count = 3
Solution = Referanced

TOPICS:
#TwoPointers

Note Corner Case: arr = [1, 1]
For this instead of taking PSE, we take PSEE (Previous Smaller or Equal Element). So, to avoid repitating subarrays.
*/


#include <bits/stdc++.h>
using namespace std;
typedef long long int lli;
typedef unsigned long long ull;



#define MOD 1000000007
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
        return std::move(vNSE);
    }

    vector<int> getPSEE(vector<int> &arr) //Previous Smaller or Equal Element
    {
        int iSize = arr.size();
        stack<int> stk;
        stk.push(0);
        vector<int> vPSEE(iSize, -1); //initializing vector knowingly with -1 to hold calculations.
        int i = 1;
        while (i < iSize)
        {
            while (!stk.empty() && arr[stk.top()] > arr[i]) // Compare this condition with NSE this is a key to get Smaller or equal elements.
            {
                stk.pop();
            }
            if (!stk.empty())
            {
                vPSEE[i] = stk.top();
            }
            stk.push(i);
            ++i;
        }
        return std::move(vPSEE);
    }


public:
    int sumSubarrayMins(vector<int>& arr) 
    {
        vector<int> vNSE = getNSE(arr);
        vector<int> vPSEE = getPSEE(arr);
        int iSum = 0;

        for (int i=0; i<arr.size(); ++i)
        {
            int iLeft = i - vPSEE[i];
            int iRight = vNSE[i] - i;
            iSum = (iSum + ((iLeft * iRight * (long long int)arr[i]) % MOD)) % MOD;
        }

        return iSum;
    }
};