/*
LeetCode 735 = https://leetcode.com/problems/asteroid-collision/description/
Date = 18-Dec-2026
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


class Solution {
public:
    vector<int> asteroidCollision(vector<int>& asteroids) 
    {
        stack<int> stk;
        int iSize = asteroids.size();
        
        for (int i=0; i<iSize; ++i)
        {
            if (stk.empty()) // [1, 1, 3] To handle this case
            {
                stk.push(asteroids[i]);
            }
            else
            {
                if (((asteroids[i] > 0) == (stk.top() > 0))  //XOR
                    || (stk.top() < 0 && asteroids[i] > 0))
                {
                    stk.push(asteroids[i]);
                }
                else
                {
                    while (!stk.empty() && stk.top() < abs(asteroids[i])
                    && (stk.top() > 0 && asteroids[i] < 0))
                    {
                        stk.pop();
                    }
                    if (!stk.empty())
                    {
                        if (stk.top() == abs(asteroids[i])
                        && (stk.top() > 0 && asteroids[i] < 0))
                        {
                            stk.pop();
                        }
                        else if (stk.top() < 0)
                        {
                            stk.push(asteroids[i]);
                        }
                    }
                    else
                    {
                        stk.push(asteroids[i]);
                    }
                }
            }
        }

        vector<int> vRes(stk.size());
        int i = vRes.size()-1;
        while (!stk.empty())
        {
            vRes[i--] = stk.top();
            stk.pop();
        }
        return vRes;
    }
};