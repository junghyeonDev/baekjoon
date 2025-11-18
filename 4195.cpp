// https://www.acmicpc.net/problem/4195
// 친구 네트워크
// 분리 집합

#include <iostream>
#include <algorithm>
#include <map>
#include <string>
using namespace std;
int T, N, parent[222222], cnt[222222];
map<string,int> idx;

int find_parent(int node) {
    if(parent[node] == node) return node;
    return parent[node] = find_parent(parent[node]);
}

void union_parent(int node1, int node2) {
    node1 = find_parent(node1);
    node2 = find_parent(node2);
    if(node1 != node2) {
        parent[node1] = node2;
        cnt[node1] = cnt[node2] = cnt[node1] + cnt[node2];
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        idx.clear();
        cin >> N;
        for(int i = 0; i < N; i++) {
            string s1, s2;
            cin >> s1 >> s2;
            if(idx[s1] == 0) {
                idx[s1] = idx.size();
                parent[idx[s1]] = idx[s1];
                cnt[idx[s1]] = 1;
            }
            if(idx[s2] == 0) {
                idx[s2] = idx.size();
                parent[idx[s2]] = idx[s2];
                cnt[idx[s2]] = 1;
            }
            union_parent(idx[s1], idx[s2]);
            cout << cnt[find_parent(idx[s1])] << '\n';
        }
    }
    return 0;
}