// https://www.acmicpc.net/problem/13549
// 숨바꼭질 3
// 0-1 bfs(O(V+E)), 다익스트라(O(ElogE), O(ElogV)), dp

#include <iostream>
#include <deque>
#define MAX_DISPLACEMENT 100000
#define INF 1000000
using namespace std;
int N, K;
deque<int> d;
int dist[MAX_DISPLACEMENT + 1];
// visited 사용 시, K = 4N - 2인 경우, N = 2N = 4N -> 4N-1 -> 4N-2(dist=2) 가
// N = 2N -> 2N-1 = 4N-2(dist = 1) 보다 더 빠르게 visit하므로 정답x
// (즉, 거리가 같은 서로 다른 노드에서 1의 비용 or 0의 비용으로 같은 노드에 도달 가능)
//
// 이를 해결하기 위해 0의 비용으로 이동하는 노드를 while문으로 한 번에 이동시키는 것이 아닌
// tp = cur * 2 만 push_front 하는 경우는 본 문제에서의 특수성에 의해 우연히 정답인 것이고
// bfs의 기본 원리를 지키지않으므로 부적절하다

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    fill(dist, dist + MAX_DISPLACEMENT + 1, INF);
    dist[N] = 0;
    d.push_back(N);
    while(!d.empty()) {
        int cur = d.front();
        if(cur == K) { // break 안해도 정답은 정답
            break;
        }
        d.pop_front();
        int tp = cur * 2;
        while(tp <= MAX_DISPLACEMENT && tp > 0 && dist[tp] > dist[cur]) {
            dist[tp] = dist[cur];
            d.push_front(tp); // 가중치가 0 인 경우 push_front 로 가중치가 1 인 간선을 이동한 경우보다 먼저 bfs
            tp *= 2;
        }
        if(cur != 0 && dist[cur - 1] > dist[cur] + 1) {
            dist[cur - 1] = dist[cur] + 1;
            d.push_back(cur - 1);
        }
        if(cur != MAX_DISPLACEMENT && dist[cur + 1] > dist[cur] + 1) {
            dist[cur + 1] = dist[cur] + 1;
            d.push_back(cur + 1);
        }
    }
    cout << dist[K];
    return 0;
}