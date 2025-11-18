// https://www.acmicpc.net/problem/4792
// 레드 불루 스패닝 트리
// 최소 스패닝 트리, 분리 집합 union-find
// 파란 간선의 수가 최대, 최소인 스패닝 트리를 구하여 K 가 해당 범위 안에 존재하는지 출력
// 크루스칼 알고리즘을 따라 blue->red 순으로 추가하면 blue 가 최대, red->blue 순으로 추가하면
// blue 가 최소인 스패닝 트리의 유효성(disjoint set 의 수가 1)과 그때의 blue 간선의 수를 알 수 있다.

#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
int N, M, K, parent[1001];
vector<pair<int,int>> red, blue;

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

bool solve() {
    int max_blue = 0, group_max = 0;
    // 파란 간선이 최대인 스패닝 트리
    iota(parent, parent + N + 1, 0);
    for(auto &[A, B] : blue) {
        if(!is_cycle(A, B)) {
            max_blue++;
            union_parent(A, B);
        }
    }
    for(auto &[A, B] : red) {
        if(!is_cycle(A, B)) {
            union_parent(A, B);
        }
    }
    for(int i = 1; i <= N; i++) {
        if(find_parent(i) == i) {
            group_max++;
        }
    }
    // 파란 간선이 최소인 스패닝 트리
    int min_blue = 0, group_min = 0;
    iota(parent, parent + N + 1, 0);
    for(auto &[A, B] : red) {
        if(!is_cycle(A, B)) {
            union_parent(A, B);
        }
    }
    for(auto &[A, B] : blue) {
        if(!is_cycle(A, B)) {
            min_blue++;
            union_parent(A, B);
        }
    }
    for(int i = 1; i <= N; i++) {
        if(find_parent(i) == i) {
            group_min++;
        }
    }
    // 두 경우 모두 스패닝 트리가 존재하고 K 가 [min_blue,max_blue] 범위인지 반환
    return group_min == 1 && group_max == 1 && min_blue <= K && K <= max_blue;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    while(true) {
        cin >> N >> M >> K;
        if(N == 0) {
            break;
        }
        red.clear();
        blue.clear();
        for(int i = 0; i < M; i++) {
            char color;
            int A, B;
            cin >> color >> A >> B;
            (color == 'R' ? red : blue).push_back({A, B});
        }
        cout << solve() << '\n';
    }
    return 0;
}