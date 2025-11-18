// https://www.acmicpc.net/problem/14675
// 단절점과 단절선
// 트리, 단절점(cut_vertex)과 단절선(bridge)
// 트리에 각 정점과 간선이 단절점 혹은 단절선인지 출력
// 단절점 : adj size > 1 이면 단절점
// 단절선 : 트리에서는 사이클이 존재하지 않으므로 모든 간선은 단절선

#include <iostream>
#include <vector>
using namespace std;
int N, Q;
vector<int> adj[100001];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N - 1; i++) {
        int A, B;
        cin >> A >> B;
        adj[A].push_back(B);
        adj[B].push_back(A);
    }
    cin >> Q;
    for(int i = 0; i < Q; i++) {
        int t, k;
        cin >> t >> k;
        if(t == 1) { // k 번 정점이 단절점인지
            cout << (adj[k].size() > 1 ? "yes" : "no") << '\n';
        } else if(t == 2) { // k 번 간선이 단절선인지
            cout << "yes" << '\n';
        }
    } 
    return 0;
}