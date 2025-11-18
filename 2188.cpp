// https://www.acmicpc.net/problem/2188
// 축사 배정
// 이분 매칭

#include <iostream>
#include <vector>
#include <memory.h>
using namespace std;
int N, M;
int visited[201], match[201]; // barn 에 대한 visited, match
vector<int> adj[201]; // adj[cow] = { barn... }

bool dfs(int cow) {
    for(int barn : adj[cow]) {
        if(visited[barn]) {
            continue;
        }
        visited[barn] = 1;
        if(!match[barn] || dfs(match[barn])) {
            match[barn] = cow;
            return true;
        }
    }
    return false;
}

int bipartite_matching() {
    int matched = 0;
    memset(match, 0, sizeof(match)); // unnecessary
    for(int cow = 1; cow <= N; cow++) {
        memset(visited, 0, sizeof(visited));
        if(dfs(cow)) {
            matched++;
        }
    }
    return matched;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 1; i <= N; i++) {
        int S;
        cin >> S;
        for(int j = 0; j < S; j++) {
            int n;
            cin >> n;
            adj[i].push_back(n);
        }
    }
    cout << bipartite_matching();
    return 0;
}