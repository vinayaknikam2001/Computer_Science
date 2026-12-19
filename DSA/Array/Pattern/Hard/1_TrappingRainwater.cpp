/*
LeetCode 42 = https://leetcode.com/problems/trapping-rain-water/
Date = 13-Nov-2022
RevisedDate = 17-Dec-2026
R-Count = 3
Solution = Referanced

TOPICS:
#TwoPointers
*/


#include <bits/stdc++.h>
using namespace std;
typedef long long int lli;
typedef unsigned long long ull;




/*Approach1 using brute force this problem could be sovled using n^2 time complexity */



/*Approach2
TC = O(N)
SC = O(N)
*/


class Solution 
{
    void getSuffixMax(vector<int>& height, vector<int>&vsMax)
    {
        vsMax.resize(height.size());
        int iMax = -1;
        for (int i=height.size()-1; i>=0; --i)
        {
            vsMax[i] = iMax;
            iMax = max(iMax, height[i]);
        }
    }
public:
    int trap(vector<int>& height) 
    {
        int iMax = -1;
        vector<int> vsMax;
        getSuffixMax(height, vsMax);
        int iRes = 0;
        for (int i=0; i<height.size(); ++i)
        {
            if (iMax != -1 && -1 != vsMax[i])
            {
                iRes += max((min(iMax, vsMax[i]) - height[i]), 0);
            }
            iMax = max(iMax, height[i]);
        }
        return iRes;
    }
};


/*Approach3
TC = O(N)
SC = O(1)
*/


class Solution {
public:
    int trap(vector<int>& height) 
    {
        int iSize = height.size();
		int iRMax = iSize-1, iLMax = 0;
		int iRPtr = iRMax-1, iLPtr = iLMax+1;
		int iWater = 0;
		while (iLPtr <= iRPtr)  //IMP! Note: here we used <= condition instead of < to handle case like [3, 0, 3]
		{
			if (height[iLMax] < height[iRMax])
			{
				if (height[iLPtr] < height[iLMax])
				{
					iWater += (height[iLMax] - height[iLPtr]);
					++iLPtr;
				}
				else
				{		
					iLMax = iLPtr++;
				}
			}
			else
			{
				if (height[iRPtr] < height[iRMax])
				{
					iWater += (height[iRMax] - height[iRPtr]);
					--iRPtr;
				}
				else
				{
					iRMax = iRPtr--;
				}
			}
		}
        return iWater;   
    }
};