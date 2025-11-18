// https://www.acmicpc.net/problem/1826
// 연료 채우기
// 그리디, 우선순위 큐
// 현재 연료량이 P 일 때, 이동 가능 거리는 항상 P 로 주유소의 위치와 무관하다.
// 따라서 현재 연료량으로 이동 가능한 위치에 있는 주유소 중 가장 연료량이 가장 많은 곳을 방문한다.

#include <iostream>
#include <algorithm>
#include <queue>
#include <vector>
using namespace std;
int N, L, P;
vector<pair<int,int>> station;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> N;
	for(int i = 0, x, p; i < N; i++) {
		cin >> x >> p;
		station.push_back({x, p});
	}
	cin >> L >> P;

	int idx = 0, cnt = 0;
	priority_queue<int> pq;
	sort(station.begin(), station.end()); // 거리순 정렬
	while(P < L) {
		while(idx < N && P >= station[idx].first)
			pq.push(station[idx++].second);
		if(pq.empty()) break;
		P += pq.top(); pq.pop();
		cnt++;
	}
	cout << (P < L ? -1 : cnt);
	return 0;
}