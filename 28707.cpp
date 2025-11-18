// https://www.acmicpc.net/problem/28707
// 배열 정렬
// 다익스트라, 해시를 사용한 집합과 맵, 트리를 사용한 집합과 맵
// 배열의 모든 순열을 노드로 간주하고 다익스트라 적용

#include <iostream>
#include <map>
#include <queue>
#include <algorithm>
#define INF 1e9
using namespace std;
int N, M;
vector<int> arr;
int operation[10][3]; // operation[op][left,right,cost]
map<vector<int>,int> dist;

void dijkstra() {
    priority_queue<pair<int,vector<int>>,vector<pair<int,vector<int>>>,greater<>> pq; // <arr,dist>
    dist[arr] = 0;
    pq.push({0, arr});
    while(!pq.empty()) {
        vector<int> cur;
        int weight;
        tie(weight, cur) = pq.top();
        pq.pop();
        if(dist.find(cur) != dist.end() && dist[cur] < weight) {
            continue;
        }
        for(int op = 0; op < M; op++) {
            vector<int> next = cur;
            swap(next[operation[op][0]], next[operation[op][1]]);
            int cost = operation[op][2];
            if(dist.find(next) == dist.end() || weight + cost < dist[next]) {
                dist[next] = weight + cost;
                pq.push({weight + cost, next});
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        int n;
        cin >> n;
        arr.push_back(n);
    }
    cin >> M;
    for(int i = 0; i < M; i++) {
        for(int j = 0; j < 3; j++) {
            cin >> operation[i][j];
        }
        operation[i][0]--, operation[i][1]--;
    }
    dijkstra();
    sort(arr.begin(), arr.end());
    cout << (dist.find(arr) == dist.end() ? -1 : dist[arr]);
    return 0;
}