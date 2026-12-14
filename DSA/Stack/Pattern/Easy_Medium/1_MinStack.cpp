/*
LeetCode 155 = https://leetcode.com/problems/min-stack/description/
Date = 09-Jun-2026
RevisedDate = 14-Dec-2026
Solution = Referanced
TC = 1) O(1)    2) O(1)
SC = 2) O(N)    2) O(N)

Note : Monotonic stack is a stack which stores the element in a specific order.
*/



#include <bits/stdc++.h>
using namespace std;
typedef long long int lli;
typedef unsigned long long ull;


/**Approch using O(N) Extra Space **/
class MinStack 
{
private:
    stack<pair<int, int>> m_STK;
public:
    MinStack() 
    {            
    }
    
    void push(int value)
    {
        pair<int, int> pr_Val;
        int iLastMin = INT_MAX;
        if (!m_STK.empty())
        {
            iLastMin = m_STK.top().second;
        }
        pr_Val.first = value;
        pr_Val.second = min(iLastMin, value);
        m_STK.push(pr_Val);
    }
    
    void pop() 
    {
        m_STK.pop();
    }
    
    int top() 
    {
        return m_STK.top().first;
    }
    
    int getMin() 
    {
        return m_STK.top().second;    
    }
};




/** Gemini Suggested code to optimize O(N) space little bit **/
class MinStack {
private:
    std::stack<int> stk;
    std::stack<int> minStk;

public:
    MinStack() {
        // Fast I/O trick for LeetCode
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(NULL);
    }
    
    void push(int val) {
        stk.push(val);
        // Push to minStk if it's empty OR val is less than or equal to current min
        if (minStk.empty() || val <= minStk.top()) {
            minStk.push(val);
        }
    }
    
    void pop() {
        // If the element being removed is the current minimum, pop it from minStk too
        if (stk.top() == minStk.top()) {
            minStk.pop();
        }
        stk.pop();
    }
    
    int top() {
        return stk.top();
    }
    
    int getMin() {
        return minStk.top();
    }
};





/** O(1) time and O (1) space complexity using mathematical formaule to keep track of minimum **/



/*
When pushing new element we do 

assume[] = {12, 15, 10};
2 * crntVal - prevMin = newVal;

So, while storing 10.
2 * 10 - 12 = 8;   //IMP! Note =  This value would be always less than crntValue. Cause upcoming crntVal is strictly lesser than prevMin.

Now min = 10 and will store 8 inside stack instead of 10.
How, will no while POP?
It's simple when value to be Popped is less than min. At that place we have stored modified value.

Next, If we got modified value how to do top() and pop() ?
1> For top just return min value that will work. Cause that's original value.
2> For pop we need to set min to it's actual prevMin value. As this one is going to be popped out.

For that, use same above formula,
Remember while popping, crntVal = min;  newVal = stored value inside stack.;  min = prevMin to be calculated again.
2 * crntMin - prevMin = crntVal;
prevMin = 2 * crntMin - crntVal;
preVMin = 2 * 10 - 8 = 20 - 8 = 12; // Done we've got our prevMin value :)

*/

typedef long long int lli;
typedef unsigned long long ull;
class MinStack 
{
private:

    stack<lli> m_STK;
    lli m_iMin;

public:
    MinStack() {
        m_iMin = INT_MAX;
    }
    
    void push(int value) 
    {
        if (m_STK.empty())
        {
            m_iMin = value;
        }
        if (value >= m_iMin)
        {
            m_STK.push(value);
        }
        else
        {
            /*
            Formula
            2 * crntVal - prevMin = newVal;
            IMP! Note =  This 'newVal' value would be always less than crntValue. 
            Cause upcoming crntVal is strictly lesser than prevMin.
            */
            lli iVal = (lli)(2 * (lli)value - m_iMin);
            m_STK.push(iVal);
            m_iMin = value;
        }
    }
    
    void pop() 
    {
        if (m_STK.top() < m_iMin)
        {
            m_iMin = (lli)(2 * m_iMin) - (lli)m_STK.top();
        }
        m_STK.pop();
    }
    
    int top() 
    {
        lli iRes = m_STK.top();
        if (m_STK.top() < m_iMin)
        {
            iRes = m_iMin;
        }
        return iRes;
    }
    
    int getMin() 
    {
        return m_iMin;
    }
};