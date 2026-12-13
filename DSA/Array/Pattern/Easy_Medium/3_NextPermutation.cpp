/*
LeetCode 31 = https://leetcode.com/problems/next-permutation/description/
Date = 12-Jun-2026
RevisedDate = 16-Nov-2026
SC = O(1)
TC = 1) To Find Peak Element From Last = O(N)
     2) To find just next big element from peak = O(N)
     3) To reverse entire thing = O(N)
     = O(N)

Testcases:
1) Arr [] = {2, 3, 5}

2) Arr [] = {2, 3 , 5, 1}
*/
#include <bits/stdc++.h> 
using namespace std;



/*Approach
Find peak element from last which is max in ascending order then
reverse the array to get next possible list element
//DSA sheet Arrays Doc (Next Permutation)
*/
vector<int> nextPermutation(vector<int> &permutation, int n)
{
    int peak=-1, siz=n-1;
    while(siz>0)
    {
        if(permutation[siz-1] < permutation[siz])
        {
            peak=siz; break;
        }
        siz--;
    }
    int near=0; n--;
    if(peak != -1)
    {
        while(n>=peak)
        {
            if(permutation[n]>permutation[peak-1])
            {
                near=n; break; // Find a value which is just greater than premutation[peak-1].
            }
            n--;
        }
    }
    else
    {
        reverse(permutation.begin(), permutation.end());
        return permutation; 
    }
    swap(permutation[near], permutation[peak-1]);
    reverse(permutation.begin()+peak, permutation.end());

    return permutation;
}


//Inbuilt C++ Method For this one
//next_permutation(permutation.begin(), permutation.end());