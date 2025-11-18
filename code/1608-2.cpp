// https://www.acmicpc.net/problem/1608
// 스타 대회
// 강한 연결 요소

// 그룹 A : 우승 가능성이 존재하는 사람(정점)
// 그룹 B : 우승 가능성이 존재하지 않는 사람
// 문제에서 주어진 방향 그래프에 대해 아래의 성질이 성립한다.
//  1. 서로 천적 관계가 없는 정점은 같은 그룹에 속한다.
//    -> 무방향 그래프로 고려 시 connected component 가 여러 개이면 모두 우승 가능하다.
//    -> 방향 그래프에서 작은 정점을 우선으로 dfs 할 때, 마지막으로 dfs 를 시작하는 정점(winner_dfs)은 우승 가능하다.
//       scc 에서 in_degree == 0 이면 우승 가능함과 동일
//  2. 천적 관계 a->b 에 대해 b 가 우승 가능하면 a 도 우승 가능하다.
// line 72 ~ 77 : 위 성질 1과 2 에 의해 winner->next 가 아닌 모든 players 의 player 는 우승 가능하다. 
// line 68 ~ 79 : 문제에서 주어진 adj 가 오름차순, players 역시 오름차순이므로 players 순회 한 번으로 구현 가능하다.

#include <iostream>
#include <queue>
#include <vector>
#define MAX 100001
using namespace std;
int N, visited[MAX], winnable[MAX];
vector<int> adj[MAX], players, result; // player : 아직 우승 가능으로 확정되지 않은 정점
queue<int> winners; // 우승 가능한 정점 중 아직 자신으로 인해 추가로 우승 가능한 다른 정점을 확인하지 않은 정점

void dfs(int node) {
    visited[node] = 1;
    for(int next : adj[node]) {
        if(!visited[next]) {
            dfs(next);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    // input
    cin >> N;
    for(int cur = 1; cur <= N; cur++) {
        int len, next;
        cin >> len;
        for(int i = 0; i < len; i++) {
            cin >> next;
            adj[cur].push_back(next);
        }
    }

    // dfs
    int winner_dfs;
    for(int node = 1; node <= N; node++) {
        if(!visited[node]) {
            dfs(node);
            winner_dfs = node;
        }
    }
    for(int node = 1; node <= N; node++) {
        if(node == winner_dfs) {
            winnable[node] = 1;
            winners.push(winner_dfs);
            continue;
        }
        players.push_back(node);
    }

    // 우승 가능한 지 확인
    while(!winners.empty()) {
        int winner = winners.front(), idx = 0;
        winners.pop();
        vector<int> next_players;
        for(int player : players) {
            while(idx < adj[winner].size() && adj[winner][idx] < player) {
                idx++;
            }
            if(idx < adj[winner].size() && adj[winner][idx] == player) {
                next_players.push_back(player);
            } else {
                winnable[player] = 1;
                winners.push(player);
            }
        }
        players = next_players;
    }

    // output
    for(int node = 1; node <= N; node++) {
        if(winnable[node]) {
            result.push_back(node);
        }
    }
    cout << result.size();
    for(int winner : result) {
        cout << ' ' << winner;
    }
    return 0;
}