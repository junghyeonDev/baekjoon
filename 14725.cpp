// https://www.acmicpc.net/problem/14725
// 개미굴
// 트리, 트라이
// map<string,Node*> 로 정렬된 상태 유지하며 트리 구조 직접 구현함

#include <iostream>
#include <string>
#include <queue>
#include <map>
using namespace std;
int N;

struct Node {
    map<string,Node*> child;
    void insert(queue<string> &path) {
        string s = path.front();
        path.pop();
        if(path.empty()) {
            child[s] = nullptr;
            return;
        }
        if(child.find(s) == child.end()) {
            child[s] = new Node;
        }
        child[s]->insert(path);
    }
} root;

void dfs(Node* n, int depth) {
    if(n == nullptr) {
        return;
    }
    for(auto p : n->child) {
        for(int i = 0; i < depth; i++) {
            cout << "--";
        }
        cout << p.first << '\n';
        dfs(p.second, depth + 1);
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0, K; i < N; i++) {
        queue<string> path;
        cin >> K;
        for(int j = 0; j < K; j++) {
            string s;
            cin >> s;
            path.push(s);
        }
        root.insert(path);
    }
    dfs(&root, 0);
    return 0;
}