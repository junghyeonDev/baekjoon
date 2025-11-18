// https://www.acmicpc.net/problem/4386
// 별자리 만들기
// MST, prim 사용

#include <iostream>
#include <queue>
#include <cmath>
using namespace std;

typedef struct edge{
    int end;
	double weight;
    bool operator<(const struct edge& e) const {
        return weight > e.weight;
    }
} Edge;

int N, start = 1;
double result, star[101][2];
bool visited[101];
priority_queue<Edge> pq;

double get_distance(int star1, int star2) {
	return sqrt(pow(star[star1][0] - star[star2][0], 2) + pow(star[star1][1] - star[star2][1], 2));
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> N;
	for(int i = 1; i <= N; i++) {
		cin >> star[i][0] >> star[i][1];
	}

	visited[start] = true;
	for(int end = 1; end <= N; end++) {
		if(end != start) {
			pq.push({end, get_distance(start, end)});
		}
	}
	while(!pq.empty()) {
		Edge e = pq.top();
		int cur = e.end;
		double distance = e.weight;
		pq.pop();
		if(visited[cur]) {
			continue;
		}
		visited[cur] = true;
		result += distance;
		for(int next = 1; next <= N; next++) {
			if(!visited[next]) {
				pq.push({next, get_distance(cur, next)});
			}
		}
	}
	printf("%.2f", result);
    return 0;
}