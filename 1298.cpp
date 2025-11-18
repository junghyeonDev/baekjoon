// https://www.acmicpc.net/problem/1298
// 노트북의 주인을 찾아서
// 이분 매칭

#include <iostream>
#include <vector>
#include <memory.h>
using namespace std;
int N, M;
int visited[101], match[101]; // laptop 에 대한 visited, match
vector<int> adj[101]; // adj[person] = { labtop... }

/* 이분 매칭(bipartite matching)에서 visited 처리 위치에 따른 dfs 함수의 다른 형태 */
// bool dfs(int person) {
//     visited[person] = 1;
//     for(int laptop : adj[person]) {
//         if(!match[laptop] || (!visited[match[laptop]] && dfs(match[laptop]))) {
//             match[laptop] = person;
//             return true;
//         }
//     }
//     return false;
// }

bool dfs(int person) {
    for(int laptop : adj[person]) {
        if(visited[laptop]) {
            continue;
        }
        visited[laptop] = 1;
        if(!match[laptop] || dfs(match[laptop])) {
            match[laptop] = person;
            return true;
        }
    }
    return false;
}

int bipartite_matching() {
    int matched = 0;
    memset(match, 0, sizeof(match));
    for(int person = 1; person <= N; person++) {
        memset(visited, 0, sizeof(visited));
        if(dfs(person)) {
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
    for(int i = 0; i < M; i++) {
        int person, laptop;
        cin >> person >> laptop;
        adj[person].push_back(laptop);
    }
    cout << bipartite_matching();
    return 0;
}