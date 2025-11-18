// https://www.acmicpc.net/problem/13904
// 과제
// 그리디, 우선순위큐
// 남은 기한이 큰 순서대로 날마다 점수가 가장 높은 과제 수행

#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
using namespace std;
int N, due, result;
vector<int> assignment[1001];
priority_queue<int> pq;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        int d, w;
        cin >> d >> w;
        assignment[d].push_back(w);
        due = max(due, d);
    }
    for(int d = due; d >= 1; d--) {
        for(int n : assignment[d]) {
            pq.push(n);
            // printf("push %d\n", n);
        }
        if(pq.empty()) {
            continue;
        }
        result += pq.top();
        // printf("pop %d\n", pq.top());
        pq.pop();
    }
    cout << result;
    return 0;
}