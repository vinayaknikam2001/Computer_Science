/*
LeetCode 239 = https://leetcode.com/problems/sliding-window-maximum/description/
Date = 14-May-2026
RevisedDate = 16-Nov-2026
Solution = Referanced
TC = O(N) = Pushing all elements inside dequeue O(N) + O(N) Removing from dequeue.
SC = O(K) = We are just using one dequeue with K elements as a time in it + O(N) If we consider vecRes also.
*/
#include<bits/stdc++.h>
using namespace std;



/*-------- Using DEQUEUE --------*/
class Solution 
{
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) 
    {
        deque<int> dq;
        vector <int> vecRes;
        for (int i=0; i<k; ++i)
        {
            while (!dq.empty() && nums[dq.back()] < nums[i])
            {
                dq.pop_back();
            }
            dq.push_back(i);
        }
        vecRes.push_back(nums[dq.front()]);

        for (int i=k; i<nums.size(); ++i)
        {
            while (!dq.empty() && dq.front() <= (i-k))
            {
                dq.pop_front();
            }

            while (!dq.empty() && nums[dq.back()] < nums[i])
            {
                dq.pop_back();
            }
            dq.push_back(i);
            vecRes.push_back(nums[dq.front()]);
        }

        return vecRes;
    }
};




/*---------- Using priority queue -----------

TC = N (Log(N)) Pushing all elements in priority queue and removing.
SC = O (N) If array is sorted in ascending order.
*/
class Solution 
{
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) 
    {        
        auto CompareX = [&nums](const int &i1, const int &i2) 
        {
            return nums[i1] < nums[i2];
        };
        int iSize = nums.size();
        vector<int> vRes;
        priority_queue<int, vector<int>, decltype(CompareX)> pq(CompareX);

        for (int i=0; i<k; ++i)
        {
            pq.push(i);
        }

        vRes.push_back(nums[pq.top()]);
        for (int i=k; i < iSize; ++i)
        {
            pq.push(i);
            while (pq.top() <= (i-k))
            {
                pq.pop();
            }
            vRes.push_back(nums[pq.top()]);
        }


        return vRes;
    }
};