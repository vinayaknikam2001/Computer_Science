/*
LeetCode 2104 = https://leetcode.com/problems/sum-of-subarray-ranges/description/
Date = 18-Dec-2022
RevisedDate = NA
R-Count = 1
Solution = Referanced

TOPICS:
#Stack

Note Corner Case: arr = [1, 1]
For this instead of taking PSE, we take PSEE (Previous Smaller or Equal Element). So, to avoid repitating subarrays.
*/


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
        return std::move(vPSEE); //IMP!: This move is unncessary as modern C++ uses NRVO
    }

    long long int sumSubarrayMinimum(vector<int>& arr) 
    {
        long long int iSum = 0;
        vector<int> vNSE = getNSE(arr);
        vector<int> vPSEE = getPSEE(arr);

        for (int i=0; i<arr.size(); ++i)
        {
            long long int iLeft = i - vPSEE[i];
            long long int iRight = vNSE[i] - i;
            iSum = (iSum + ((iLeft * iRight * (long long int)arr[i])));
        } 
        return iSum;
    }

    vector<int> getNGE(vector<int> &arr)
    {
        int iSize = arr.size();
        vector<int> vNGE(iSize, iSize);
        stack<int> stk;
        for (int i=iSize-1; i>=0; --i)
        {
            while (!stk.empty() && arr[stk.top()] <= arr[i])
            {
                stk.pop();
            }
            if (!stk.empty())
            {
                vNGE[i] = stk.top();
            }
            stk.push(i);
        }
        return vNGE;
    }

    vector<int> getPGEE(vector<int> &arr)
    {
        int iSize = arr.size();
        vector<int> vPGEE(iSize, -1);
        stack<int> stk;
        for (int i=0; i<iSize; ++i)
        {
            while (!stk.empty() && arr[stk.top()] < arr[i])
            {
                stk.pop();
            }
            if (!stk.empty())
            {
                vPGEE[i] = stk.top();
            }
            stk.push(i);
        }
        return vPGEE;
    }

    long long int sumSubarrayMaximum(vector<int> &arr)
    {
        vector<int> vNGE = getNGE(arr);
        vector<int> vPGEE = getPGEE(arr);
        long long int iSum = 0;
        for (int i=0; i<arr.size(); ++i)
        {
            long long int iLeft = i - vPGEE[i];
            long long int iRight = vNGE[i] - i;
            iSum = (iSum + ((iLeft * iRight * (long long int)arr[i])));
        }
        return iSum;
    }

public:
    long long subArrayRanges(vector<int>& nums) 
    {
        return ((sumSubarrayMaximum(nums) - sumSubarrayMinimum(nums)));
    }
};


/*

0 1 2
1 2 3

1     = 1 - 1 = 0        2      = 2-2 =0   3 = 3-3 = 0
1 2   = 2 - 1 = 1        2 3    = 3-2 =1   
1 2 3 = 3 - 1 = 2         
*/