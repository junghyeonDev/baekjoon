#include <iostream>
#include <queue>
#include <unordered_map>
using namespace std;
unordered_map<long long int, bool> map;

bool isVisited(long long int num) {
    return map.find(num) != map.end();
}

int main() {
    long long int A, B;
    cin >> A >> B;
    bool isReached = false;
    queue<pair<long long int,int>> q;
    q.push(make_pair(A, 1));
    while(!q.empty()) {
        pair<long long int,int> p = q.front();
        long long int n = p.first;
        int depth = p.second;
        q.pop();
        if(n == B) {
            isReached = true;
            cout << depth;
            break;
        }
        map.insert({n,true});
        long long int nq1 = 2 * n;
        if(nq1 <= B && !isVisited(nq1)) {
            q.push(make_pair(nq1, depth + 1));
        }
        long long int nq2 = 10 * n + 1;
        if(nq2 <= B && !isVisited(nq2)) {
            q.push(make_pair(nq2, depth + 1));
        }
    }
    if(!isReached) {
        cout << -1;
    }
    return 0;
}