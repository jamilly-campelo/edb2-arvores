#include <bits/stdc++.h>
using namespace std;

int main() {
    vector <int> v = {10, 14, 8, 4, 6, 12, 7, 5, 9, 3, 11, 16};
    // priority_queue<int> pq(v.begin(), v.end());
    priority_queue<int, vector<int>, greater<int>> pq(v.begin(), v.end());

    while (!pq.empty()) {
        cout << pq.top() << " ";
        pq.pop();
    }

    cout << '\n';

    return 0;
}