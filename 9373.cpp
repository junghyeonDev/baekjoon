// https://www.acmicpc.net/problem/9373
// 복도 뚫기
// 최소 스패닝 트리
// 좌측 벽, 우측 벽, 각 센서를 node 로 취급
// 각 node 간의 weight : 두 node 사이를 통과할 수 있는 가장 큰 원의 반지름
// 좌측 벽과 우측 벽이 union 될 때까지 크루스칼 알고리즘(sort edge by weight -> union-find)
// 두 벽이 union 되었다는 것은 두 벽 사이를 통과할 수 있을 때까지 탐색 완료하였음을 의미
//  - 각 벽을 무한한 크기의 센서로 생각할 수 있음(지구는 둥글지만 지평선은 직선인 것처럼)
// 위 과정에서 마지막으로 union 된 edge 의 weight 출력

#include <iostream>
#include <algorithm>
#include <cmath>
#include <numeric> // iota -> parent 초기화
#include <vector>
#define LEFT 0
#define RIGHT N
using namespace std;

struct Point {
    long long x, y, r;
};

struct Edge {
    int from, to;
    double weight;
    bool operator<(const Edge& e) const {
        return weight < e.weight;
    }
};

int T, N, parent[1002];
long long W;
vector<Point> censors;
vector<Edge> edges;

double dist(int from, int to) { // from < to
    if(from == LEFT && to == RIGHT) {
        return W;
    }
    if(from == LEFT) {
        return max((long long)0, censors[to].x - censors[to].r);
    }
    if(to == RIGHT) {
        return max((long long)0, W - censors[from].x - censors[from].r);
    }
    return max(0.0, sqrt((censors[from].x - censors[to].x) * (censors[from].x - censors[to].x)
                       + (censors[from].y - censors[to].y) * (censors[from].y - censors[to].y))
                    - censors[from].r - censors[to].r);
}

int find_parent(int node) {
    if(parent[node] == node) {
        return node;
    }
    return parent[node] = find_parent(parent[node]);
}

void union_parent(int node1, int node2) {
    node1 = find_parent(node1);
    node2 = find_parent(node2);
    if(node1 != node2) {
        parent[node2] = node1;
    }
}

bool is_cycle(int node1, int node2) {
    return find_parent(node1) == find_parent(node2);
}

// 마지막으로 추가된 간선을 반환
double kruskal() {
    double result;
    for(Edge e : edges) {
        // left wall 과 right wall 이 연결되면 break
        if(find_parent(LEFT) == find_parent(RIGHT)) {
            break;
        }
        if(!is_cycle(e.from, e.to)) {
            union_parent(e.from, e.to);
            result = e.weight;
        }
    }
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        censors.clear();
        edges.clear();
        cin >> W >> N;
        censors.push_back({0,0,0}); // idx 맞추기 위해 추가
        for(int i = 0; i < N; i++) {
            int x, y, r;
            cin >> x >> y >> r;
            censors.push_back({x, y, r});
        }
        N++; // idx - 0 : left wall, N : right wall
        iota(parent, parent + N + 1, 0); // 0,1,...,N (노드 자기 자신)
        for(int from = 0; from <= N; from++) {
            for(int to = from + 1; to <= N; to++) {
                edges.push_back({from, to, dist(from, to)});
            }
        }
        sort(edges.begin(), edges.end());
        cout.precision(10);
        cout << fixed << kruskal() / 2 << '\n';
    }
    return 0;
}