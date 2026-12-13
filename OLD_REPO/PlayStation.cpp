#include <bits/stdc++.h>
using namespace std;
typedef long long int lli;
typedef unsigned long long ull;
    

struct CompareX {
    bool operator()(const Point& a, const Point& b) const {
        return a.x > b.x; // Returning 'true' means 'b' has higher priority than 'a'
    }
};

int main() {
    std::vector<Point> vec = {{1, 5}, {3, 2}, {2, 8}};
    // Vector sort needs standard < logic, so we reverse the condition for ascending:
    std::sort(vec.begin(), vec.end(), [](const Point& a, const Point& b) {
        return a.x < b.x; // Ascending: (1,5), (2,8), (3,2)
    });

    cout << "Vec: " << endl;
        

    // Priority Queue uses the Functor type:
    std::priority_queue<Point, std::vector<Point>, CompareX> pq;
    pq.push({1, 5}); pq.push({3, 2}); pq.push({2, 8});
    // pq.top() will be {1, 5} (Min-heap based on x)
}