// https://www.acmicpc.net/problem/1150
// 백업
// 그리디, 우선순위 큐
// 초기 상태에서 인접한 각 묶음에 대해 고유한 idx(아래 코드에서는 끝 값) 와 length 에 대해 min heap 에서 pop
// invalid 하다면 continue
// {양 옆의 valid length - 현재 length} 를 pq 에 push
// K 개의 valid 한 length 합을 출력

// a-b-c-d 와 같은 상태에서 2 개의 묶음이 필요하고 b-c 가 최단거리라 가정
// pq pop -> b-c valid -> {a-b + c-d - b-c} push, 이때 idx 값은 그대로 유지
// 이후 valid 한 값이 하나 더 나올 때까지 pop 을 진행하면 {a-b + c-d - b-c} 을 만나게 되고
// 이는 곧 a-b 와 c-d 의 거리의 합이 최단거리가 됨(증명 : MCMF)
// MCMF 이지만 우선순위 큐를 사용하여 증가경로를 찾는 상황

// 시행 착오 : struct Cable(from, to index) 과 같은 형태로 양 인덱스를 모두 저장하여 구현하려 시도함
//           left, right, valid 배열과 각 Cable 을 이어주는 고유한 값의 부재로 구현이 복잡하였음
// 아래 코드에서 여러 묶음을 합치더라도 고유한 값을 그대로 유지하고 이를 valid, left, right, dist 배열에 모두 동일하게 사용

// 참고용 테스트 케이스
// 7 3
// 0 10 12 13 15 25 125

#include <iostream>
#include <vector>
#include <queue>
#define INF 1e9
using namespace std;

int N, K, company[100001], l[100001], r[100001], dist[100002];
bool invalid[100001];
priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq; // <length,root_company_idx>

int solve() {
    int result = 0, cnt = 0;
    int test = 0;
    while(cnt < K) {
        auto [length, idx] = pq.top(); // idx 는 각 묶음의 고유한 값, 양 옆과 합쳐도 변경되지 않음
        pq.pop();

        if(invalid[idx]) continue;
        result += length;
        cnt++;

        dist[idx] = dist[l[idx]] + dist[r[idx]] - dist[idx]; // 양 옆의 묶음과 병합
        pq.push({dist[idx], idx});
        invalid[l[idx]] = invalid[r[idx]] = true; // 병합된 묶음은 invalid
        l[idx] = l[l[idx]]; // 기존 left 제거
        r[idx] = r[r[idx]]; // 기존 right 제거
        l[r[idx]] = r[l[idx]] = idx; // 새로운 left, right 와 idx 연결
    }
    return result;
}

int main() {
    cin >> N >> K;
    for(int i = 1; i <= N; i++) {
        cin >> company[i];
        l[i] = i - 1;
        r[i] = i + 1;
        if(i > 1) {
            dist[i] = company[i] - company[i - 1];
            pq.push({dist[i], i});
        }
    }
    r[0] = 1;
    l[N + 1] = N;
    dist[1] = dist[N + 1] = INF; // 0~1, N~N+1
    cout << solve();
    return 0;
}