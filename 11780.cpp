// https://www.acmicpc.net/problem/11780
// 플로이드
// 플로이드 와샬(Floyd Warshall) 알고리즘

#include <iostream>
#include <vector>
#define INF 1000000000
#define MAX(x,y) ((x) > (y) ? (x) : (y))
#define MIN(x,y) ((x) < (y) ? (x) : (y))
using namespace std;
int N, M;
int adj[101][101];
int dist[101][101];
int tracking[101][101];
vector<int> path;

void floyd_warshall() {
    for(int inter_node = 1; inter_node <= N; inter_node++) {
        for(int from = 1; from <= N; from++) {
            for(int to = 1; to <= N; to++) {
                if(dist[from][to] > dist[from][inter_node] + dist[inter_node][to]) {
                    dist[from][to] = dist[from][inter_node] + dist[inter_node][to];
                    tracking[from][to] = inter_node;
                }
            }
        }
    }
}

void make_path(int from, int to) {
    int inter_node = tracking[from][to];
    if(inter_node == 0) {
        return;
    }
    make_path(from, inter_node);
    path.push_back(inter_node);
    make_path(inter_node, to);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < M; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        if(adj[from][to] == 0 || adj[from][to] > weight) {
            adj[from][to] = weight;
        }
    }

    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            if(i != j && adj[i][j] == 0) {
                dist[i][j] = INF;
            } else {
                dist[i][j] = adj[i][j];
            }
        }
    }
    floyd_warshall();

    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            cout << (dist[i][j] == INF ? 0 : dist[i][j]) << ' ';
        }
        cout << '\n';
    }
    for(int start = 1; start <= N; start++) {
        for(int end = 1; end <= N; end++) {
            if(start == end || dist[start][end] == INF) {
                cout << 0 << '\n';                
            } else {
                path.clear();
                make_path(start, end);
                cout << 2 + path.size() << ' ' << start << ' ';
                for(int node : path) {
                    cout << node << ' ';
                }
                cout << end << '\n';
            }
        }
    }
    return 0;
}