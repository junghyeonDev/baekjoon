// https://www.acmicpc.net/problem/2109
// 순회강연
// 그리디, 우선순위큐

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;
int N, day, result;
vector<int> lecture[10001];
priority_queue<int> pq;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        int p, d;
        cin >> p >> d;
        lecture[d].push_back(p);
        day = max(day, d);
    }
    for(int d = day; d >= 1; d--) {
        for(int n : lecture[d]) {
            pq.push(n);
        }
        if(pq.empty()) {
            continue;
        }
        result += pq.top();
        pq.pop();
    }
    cout << result;
    return 0;
}