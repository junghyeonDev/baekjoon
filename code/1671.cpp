// https://www.acmicpc.net/problem/1671
// 상어의 저녁식사
// group A : 잡아먹힐 상어, victim
// group B : 잡아먹을 상어, predator or predator + MAX (한 predator 는 최대 두 마리의 victim 을 먹을 수 있다)
// 각 victim 에 대해 bipartite_matching
// 시행착오 
//  - 동일한 값을 가진 서로 다른 두 shark 를 처리할 때,
//    (실패) dead 배열을 추가하여 이미 죽은 상어에 대해서는 dfs 하지 않는 방식으로 시도
//    (성공) idx 가 더 큰 상어가 다른 상어를 잡아먹도록 수정
// 추가
//  - (조건) 한 predator 는 최대 두 마리의 victim 을 먹을 수 있다
//    predator group 에 각 상어를 두 번 추가(predator, predator + MAX)하는 방식 사용했지만
//    bipartite_matching 에서 dfs 를 두 번 호출하는 방법도 있다

#include <iostream>
#include <vector>
#include <memory.h>
#define MAX 51
using namespace std;

struct shark {
    int idx, size, speed, intelligence;
    bool operator<=(shark &s) {
        if(size == s.size && speed == s.speed && intelligence == s.intelligence) {
            return idx < s.idx;
        }
        return (size <= s.size && speed <= s.speed && intelligence <= s.intelligence);
    }
};

int N;
shark arr[MAX];
int visited[2 * MAX], match[2 * MAX]; // predator 에 대한 visited, match
vector<int> adj[2 * MAX]; // adj[victim] = { predator... }

bool dfs(int victim) {
    for(int predator : adj[victim]) {
        if(visited[predator]) {
            continue;
        }
        visited[predator] = 1;
        if(!match[predator] || dfs(match[predator])) {
            match[predator] = victim;
            return true;
        }
    }
    return false;
}

int bipartite_matching() {
    int matched = 0;
    memset(match, 0, sizeof(match));
    for(int victim = 1; victim <= N; victim++) {
        memset(visited, 0, sizeof(visited));
        if(dfs(victim)) {
            matched++;
        }
    }
    return matched;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        arr[i].idx = i;
        cin >> arr[i].size >> arr[i].speed >> arr[i].intelligence;        
    }
    for(int victim = 1; victim <= N; victim++) {
        for(int predator = 1; predator <= N; predator++) {
            if(victim == predator) {
                continue;
            }
            if(arr[victim] <= arr[predator]) {
                adj[victim].push_back(predator);
                adj[victim].push_back(predator + MAX);
            }
        }
    }
    cout << N - bipartite_matching();
    return 0;
}