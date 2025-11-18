// https://www.acmicpc.net/problem/16566
// 카드 게임
// 이분 탐색
// try 1 : 정렬 + 이분탐색 + visited -> 맞았습니다!!, 33308KB, 752ms
// try 2 : 정렬 + 이분탐색 + disjoint set(union-find) -> 맞았습니다!!, 33312KB, 732ms

// try 1

// #include <iostream>
// #include <algorithm>
// using namespace std;
// int N, M, K;
// int deck[4000000], card[10000], visited[4000000];

// int main() {
// 	cin.tie(NULL);
// 	cout.tie(NULL);
// 	ios_base::sync_with_stdio(false);

//     cin >> N >> M >> K;
//     for(int i = 0; i < M; i++) {
//         cin >> deck[i];
//     }
//     for(int i = 0; i < K; i++) {
//         cin >> card[i];
//     }
//     sort(deck, deck + M);
//     for(int i = 0; i < K; i++) {
//         int* cur = upper_bound(deck, deck + M, card[i]);
//         while(visited[cur - deck]) {
//             cur++;
//         }
//         visited[cur - deck] = 1;
//         cout << *cur << '\n';
//     }
//     return 0;
// }

// try 2

#include <iostream>
#include <algorithm>
using namespace std;
int N, M, K;
int deck[4000000], card[10000];
int parent[4000000];

int find_parent(int node) {
    if(parent[node] == node) {
        return node;
    }
    return parent[node] = find_parent(parent[node]);
}

void union_parent(int node1, int node2) {
    node1 = find_parent(node1);
    node2 = find_parent(node2);
    if(node1 == node2) {
        return;
    }
    parent[node1] = node2; // 본 코드의 main 에서 node1 < node2 이고 오름차순 정렬에서의 upper_bound index 를 find 하므로 node2 를 parent 로 설정
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M >> K;
    for(int i = 0; i < M; i++) {
        cin >> deck[i];
        parent[i] = i;
    }
    for(int i = 0; i < K; i++) {
        cin >> card[i];
    }
    sort(deck, deck + M);
    for(int i = 0; i < K; i++) {
        int chosen = find_parent(upper_bound(deck, deck + M, card[i]) - deck);
        cout << deck[chosen] << '\n';
        union_parent(chosen, chosen + 1);
    }
    return 0;
}
