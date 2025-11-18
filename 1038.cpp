// https://www.acmicpc.net/problem/1038
// 감소하는 수
// 일종의 브루트포스

#include <iostream>
#include <vector>
#include <queue>
using namespace std;
int N, num[10];

// 0, 1, ... , 8, 9
// 10 20 21 30 31 32 40 41 42 .. 91 98
// 210 

long long solve(int num) {
    queue<long long> q;
    vector<long long> v;
    for(int i = 0; i < 10; i++) {
        q.push(i);
        v.push_back(i);
    }
    while(!q.empty()) {
        long long cur = q.front();
        q.pop();
        int last = cur % 10;
        for(int i = 0; i < last; i++) {
            q.push(cur * 10 + i);
            v.push_back(cur * 10 + i);
        }
    }
    if(num >= v.size()) {
        return -1;
    }
    return v[num];
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    cout << solve(N);
    return 0;
}