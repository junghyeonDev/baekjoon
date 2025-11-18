// https://www.acmicpc.net/problem/10775
// 공항
// 분리 집합(union-find), 그리디

#include <iostream>
using namespace std;
int G, P, cur, result;
int parent[100001];
bool gate[100001];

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

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> G >> P;
    for(int i = 1; i <= G; i++) {
        parent[i] = i;
    }
    result = P;
    for(int i = 0; i < P; i++) {
        cin >> cur;
        int cur_parent = find_parent(cur);
        if(cur_parent == 0) {
            result = i;
            break;
        }
        union_parent(cur_parent - 1, cur_parent);
    }
    cout << result;
    return 0;
}