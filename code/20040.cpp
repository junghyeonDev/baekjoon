// https://www.acmicpc.net/problem/20040
// 사이클 게임
// 분리 집합(disjoint set), union-find

#include <iostream>
using namespace std;
int N, M, result = 0; // M 번째까지 사이클x -> 0 출력
int parent[500000];

int find_parent(int node) {
    if(parent[node] == node) {
        return node;
    }
    return parent[node] = find_parent(parent[node]);
}

bool union_parent(int node1, int node2) {
    node1 = find_parent(node1);
    node2 = find_parent(node2);
    if(node1 == node2) { // node1, node2를 union하면 cycle 형성
        return true;
    }
    parent[node1] = node2;
    return false;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++) { // node : 0 ~ N-1
        parent[i] = i;
    }
    for(int i = 1; i <= M; i++) {
        int A, B;
        cin >> A >> B;
        // 이미 동일한 disjoint subset에 속한다면(parent 가 같다면) A, B를 이으면 cycle 형성
        if(union_parent(A, B)) {
            result = i;
            break;
        }
    }
    cout << result;
    return 0;
}