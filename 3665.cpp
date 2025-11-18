// https://www.acmicpc.net/problem/3665
// 최종 순위
// 위상 정렬

#include <iostream>
#include <algorithm>
#include <queue>
#include <set>
#include <vector>
using namespace std;
int T, N, arr[500], M;
set<pair<int,int>> s;
vector<int> visited, in_degree;
vector<vector<int>> adj;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> T;
	while(T--) {
		s.clear();
		cin >> N;
		for(int i = 0; i < N; i++)
			cin >> arr[i];
		adj.assign(N + 1, {});
		visited.assign(N + 1, 0);
		in_degree.assign(N + 1, 0);
		cin >> M;
		for(int i = 0, a, b; i < M; i++) {
			cin >> a >> b;
			s.insert(minmax(a, b));
		}
		for(int i = 0; i < N; i++) for(int j = i + 1; j < N; j++)
			if(s.find(minmax(arr[i], arr[j])) != s.end()) {
				adj[arr[j]].push_back(arr[i]);
				in_degree[arr[i]]++;
			} else {
				adj[arr[i]].push_back(arr[j]);
				in_degree[arr[j]]++;
			}
		queue<int> zero_in_degree, topological_order;
		for(int i = 1; i <= N; i++)
			if(in_degree[i] == 0)
				zero_in_degree.push(i);
		bool specific = true, impossible = false;
		while(!zero_in_degree.empty() && !impossible) {
			if(zero_in_degree.size() > 1) {
				specific = false;
				break;
			}
			int cur = zero_in_degree.front(); zero_in_degree.pop();
			visited[cur] = 1;
			topological_order.push(cur);
			for(int next : adj[cur]) {
				if(visited[next]) {
					impossible = true;
					break;
				}
				in_degree[next]--;
				if(in_degree[next] == 0)
					zero_in_degree.push(next);
			}
		}
		if(impossible || topological_order.size() != N) cout << "IMPOSSIBLE" << '\n';
		else if(!specific) cout << '?' << '\n';
		else while(!topological_order.empty()) {
			cout << topological_order.front() << ' ';
			topological_order.pop();
		}
	}
	return 0;
} 