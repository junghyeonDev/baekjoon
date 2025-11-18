// https://www.acmicpc.net/problem/1017
// 소수 쌍
// 이분 매칭(dfs 활용), 에라토스테네스의 체
// step 1 : 에라토스테네스의 체를 활용하여 is_prime 전처리 -> adj
// step 2 : arr[0] 과 연결가능한 각 요소(arr[i])에 대해 arr[0] 과 arr[i] 를 고정
// step 3 : arr[0], arr[i] 를 제외한 모든 요소를 이분매칭(짝수 그룹 및 홀수 그룹)

#include <iostream>
#include <vector>
#include <algorithm>
#include <memory.h>
#define NODE 50
#define MAX 2000
#define A 0 // 홀짝에 따라 그룹을 나눔, arr[0] 은 A 고정
#define B 1 // 홀짝에 따라 그룹을 나눔
using namespace std;
bool is_prime[MAX + 1], visited[NODE];
int N, arr[NODE], group[NODE], match[NODE]; // N 은 짝수
vector<int> adj[NODE], result;

void fill_is_prime() {
    memset(is_prime, true, sizeof(is_prime));
    for(int i = 2; i <= MAX; i++) {
        if(is_prime[i]) {
            int cur = 2 * i;
            while(cur <= MAX) {
                is_prime[cur] = false;
                cur += i;
            }
        }
    }
}

bool dfs(int idx) {
    for(int idx_next : adj[idx]) { // adj 에 의해 서로 다른 그룹임이 보장
        if(visited[idx_next]) {
            continue;
        }
        visited[idx_next] = true;
        // 바로 연결가능하거나
        // 연결하려는 노드(idx_next)에 연결된 노드(match[idx_next])를 수정하여 연결가능하면
        if(match[idx_next] == -1 || dfs(match[idx_next])) {
            match[idx] = idx_next; // (idx,idx_next) 매칭
            match[idx_next] = idx; // (idx_next,idx) 매칭
            return true;
        }
    }
    return false;
}

void solve() {
    // adj
    for(int i = 0; i < N; i++) { // arr[i] 와
        for(int j = i + 1; j < N; j++) { // arr[j] 에 대해
            if(is_prime[arr[i] + arr[j]]) { // 연결가능한 지 확인(소수판정)
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }
    // 이분 매칭
    for(int i = 1; i < N; i++) { // 두 번째 값부터
        if(is_prime[arr[0] + arr[i]]) { // arr[0] : group A, arr[i] : group B
            memset(match, -1, sizeof(match)); // match 초기화
            int matched = 1; // (0, i) 매칭
            match[0] = i;
            match[i] = 0;
            for(int j = 0; j < N; j++) {
                if(group[j] == A && match[j] == -1) { // A 그룹이고 아직 연결 안 된 경우에 대해
                    memset(visited, false, sizeof(visited)); // visited 초기화 후
                    visited[0] = visited[i] = true; // (0,i) 은 고정, 이분 매칭(dfs)에 의해 수정되지않음
                    if(dfs(j)) { // 이분 매칭
                        matched++;
                    }
                }
            }
            if(matched * 2 == N) { // 모두 매칭되면 result 추가
                result.push_back(arr[i]);
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
        if(i == 0) {
            group[0] = A;
        } else {
            // arr[0] % 2 를 기준으로 group 분리
            group[i] = (arr[0] % 2 == arr[i] % 2 ? A : B);
        }
    }
    fill_is_prime(); // 에라토스테네스의 체
    solve(); // 소수판정(adj) 및 이분 매칭
    sort(result.begin(), result.end());
    if(result.size() == 0) {
        cout << -1;
        return 0;
    }
    for(int n : result) {
        cout << n << ' ';
    }
    return 0;
}