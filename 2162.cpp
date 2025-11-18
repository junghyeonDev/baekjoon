// https://www.acmicpc.net/problem/2162
// 선분 그룹
// 선분 교차 판정, disjoint set(분리 집합, union-find)
// 모든 조합에 대해 선분 교차 판정, 교차 한다면 union

#include <iostream>
#include <algorithm>
using namespace std;
int N, line[4][3000];
int group, max_group_size = 1, group_size[3000], parent[3000];

int find_parent(int node) {
    if(parent[node] == node) {
        return node;
    }
    return parent[node] = find_parent(parent[node]);
}

void union_parent(int node1, int node2) {
    node1 = find_parent(node1);
    node2 = find_parent(node2);
    if(node1 == node2) {
        return; // union not occurred
    }
    parent[node2] = node1; // union occurred
    group--;
    group_size[node1] += group_size[node2];
    group_size[node2] = 0; // unnecessary
    max_group_size = max(max_group_size, group_size[node1]);
    return;
}

bool is_cycle(int node1, int node2) {
    return find_parent(node1) == find_parent(node2);
}

int ccw(pair<int,int> p1, pair<int,int> p2, pair<int,int> p3) {
    int S = p1.first * p2.second + p2.first * p3.second + p3.first * p1.second - (p2.first * p1.second + p3.first * p2.second + p1.first * p3.second);
    if(S > 0) return 1;
    if(S == 0) return 0;
    return -1;
}

bool is_intersect(pair<int,int> p1, pair<int,int> p2, pair<int,int> p3, pair<int,int> p4) {
    int line1_ccw = ccw(p1, p2, p3) * ccw(p1, p2, p4);
    int line2_ccw = ccw(p3, p4, p1) * ccw(p3, p4, p2);
    if(line1_ccw == 0 && line2_ccw == 0) {
        if(p1 > p2) swap(p1, p2);
        if(p3 > p4) swap(p3, p4);
        return p3 <= p2 && p1 <= p4;
    }
    return line1_ccw <= 0 && line2_ccw <= 0;
}

void solve() {
    group = N;
    for(int i = 0; i < N; i++) {
        parent[i] = i;
        group_size[i] = 1;
    }
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            if(i == j || is_cycle(i, j)) {
                continue;
            }
            if(is_intersect({line[0][i], line[1][i]}, {line[2][i], line[3][i]}, {line[0][j], line[1][j]}, {line[2][j], line[3][j]})) {
                union_parent(i, j);
                // printf("union %d %d\n", i, j);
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
        for(int j = 0; j < 4; j++) {
            cin >> line[j][i];
        }
    }
    solve();
    cout << group << '\n' << max_group_size;
    return 0;
}