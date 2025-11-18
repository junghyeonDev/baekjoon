// https://www.acmicpc.net/problem/1068
// 트리
// dfs, 트리

#include <iostream>
#include <vector>
using namespace std;
int N, root, delete_node, leaf_node;
bool visited[50];
vector<int> child[50];

void dfs(int node) {
    visited[node] = true;
    int not_visited = 0;
    for(int ch : child[node]) {
        if(!visited[ch]) {
            not_visited++;
        }
    }
    if(not_visited == 0) {
        leaf_node++;
        return;
    }
    for(int ch : child[node]) {
        if(!visited[ch]) {
            dfs(ch);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        int parent;
        cin >> parent;
        if(parent == -1) {
            root = i;
            continue;
        }
        child[parent].push_back(i);
    }
    cin >> delete_node;
    visited[delete_node] = true;
    if(delete_node == root) {
        cout << leaf_node;
        return 0;
    }
    dfs(root);
    cout << leaf_node;
    return 0;
}