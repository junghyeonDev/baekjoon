// https://www.acmicpc.net/problem/11406
// 책 구매하기 2
// 최대 유량, 이분 매칭
// 11405번(책 구매하기)에서 배송비가 최대 구매가능한 책의 수로 변경되어
// 14405번 MCMF 코드를 순수 에드몬드-카프로 변경함

#include <iostream>
#include <queue>
#include <vector>
#include <memory.h>
#define MAX (100)
#define NODE ((MAX + 1) * 2)
#define SOURCE (0)
#define SINK (NODE - 1)
#define INF (1e9)
using namespace std;
int N, M;
// 에드몬드-카프
int capacity[NODE][NODE]; // 최대 용량
int flow[NODE][NODE]; // 실제 유량
int parent[NODE]; // visited + tracking
vector<int> adj[NODE]; // 노드 번호 adj

// 최대 유량일 때의 최소 비용을 반환
int maximum_flow(int source, int sink) {
    memset(flow, 0, sizeof(flow));
    int total_flow = 0; // 총 비용
    while(true) {
        memset(parent, -1, sizeof(parent));
        queue<int> q; // bfs
        q.push(source);
        while(!q.empty() && parent[sink] == -1) {
            int cur = q.front();
            q.pop();
            for(int next : adj[cur]) { // 인접 노드에 대해
                // 잔여 용량 > 0 && not visited
                if(capacity[cur][next] - flow[cur][next] > 0 && parent[next] == -1) {
                    q.push(next);
                    parent[next] = cur;
                }
            }
        }
        if(parent[sink] == -1) { // source -> sink 경로x
            break;
        }
        int additional_flow = INF; // 찾아낸 경로 중 최소 잔여 용량
        for(int p = sink; p != source; p = parent[p]) { // sink -> soucre 로 tracking 하며
            additional_flow = min(additional_flow, capacity[parent[p]][p] - flow[parent[p]][p]); // 최소 잔여 용량 계산
        }
        for(int p = sink; p != source; p = parent[p]) { // 다시 순회하며
            flow[parent[p]][p] += additional_flow; // 최소 잔여 용량만큼 유량 추가
            flow[p][parent[p]] -= additional_flow; // 용량이 0 인 가상의 간선에 -additional_flow 의 유량이 흐른다고 간주(핵심)
        }
        total_flow += additional_flow;
    }
    return total_flow;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    // customer -> sink 연결, 비용 0
    for(int customer = 1; customer <= N; customer++) {
        cin >> capacity[customer + MAX][SINK];
        adj[customer + MAX].push_back(SINK);
        adj[SINK].push_back(customer + MAX);
    }
    // source -> bookstore 연결, 비용 0
    for(int bookstore = 1; bookstore <= M; bookstore++) {
        cin >> capacity[SOURCE][bookstore];
        adj[SOURCE].push_back(bookstore);
        adj[bookstore].push_back(SOURCE);
    }
    // bookstore -> customer 연결, 용량 입력
    for(int bookstore = 1; bookstore <= M; bookstore++) {
        for(int customer = 1; customer <= N; customer++) {
            int celling_limit; // 각 서점이 각 사람들에게 팔 수 있는 책 최대 권 수
            cin >> celling_limit;
            capacity[bookstore][customer + MAX] += celling_limit;
            // capacity[customer + MAX][bookstore] += celling_limit;
            adj[bookstore].push_back(customer + MAX);
            adj[customer + MAX].push_back(bookstore);
        }
    }
    cout << maximum_flow(SOURCE, SINK);
    return 0;
}