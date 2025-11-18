// https://www.acmicpc.net/problem/3830
// 교수님은 기다리지 않는다
// 분리 집합
// union-find 알고리즘에 root 까지의 거리를 추가하고 find, union 과정에서 root 를 지속적으로 갱신함
// union-by-rank 최적화까지 적용하려다 실패함
// dist 값의 갱신은 find 을 통한 경로 압축(Path Compression) 이후에 진행함에 주의

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <numeric>
using namespace std;
int N, M;
int parent[100001];
int dist[100001]; // parent 에 비해 얼마나 무거운지

int find_parent(int node) {
    if(parent[node] == node) {
        return node;
    }
    int result = find_parent(parent[node]);
    dist[node] += dist[parent[node]];
    return parent[node] = result;
}

// node2 가 node1 보다 weight 무거움
void union_parent(int node1, int node2, int weight) {
    int root1 = find_parent(node1);
    int root2 = find_parent(node2);
    if(root1 != root2) {
        dist[root2] = weight + dist[node1] - dist[node2];
        parent[root2] = root1;
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    while(true) {
        cin >> N >> M;
        if(N == 0 && M == 0) {
            break;
        }
        iota(parent, parent + N + 1, 0);
        memset(dist, 0, sizeof(dist));
        for(int i = 0, A, B, diff; i < M; i++) {
            char op;
            cin >> op >> A >> B;
            if(op == '!') {
                cin >> diff; // B 가 A 보다 w 그램 무겁다
                union_parent(A, B, diff);
            } else if(op == '?') {
                if(find_parent(A) != find_parent(B)) {
                    cout << "UNKNOWN\n";
                    continue;
                }
                cout << dist[B] - dist[A] << '\n';
            }
        }
    }
    return 0;
}