// https://www.acmicpc.net/problem/1202
// 보석 도둑
// 힙, 우선순위큐, 그리디, 정렬

// 보석 N 개, 가방 K 개, 한 가방에 최대 보석 1개
// 가방 무게 작은 순
// 가방에 들어갈 수 있는 보석중 가장 가치가 높은 보석을 추가

// 가방 pq 무게 작은 순
// 보석 무게 작은 순 정렬
// 보석 pq 가치 높은 순, 가치 같으면 무게 낮은 순
// 한 가방에 대해 가방에 들어갈 수 있는 보석은 모두 pq 에 추가
// 우선순위 가장 높은(그리디) 보석 가방에 넣음

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

typedef struct jewel {
    int weight, price;
    bool operator<(const struct jewel& j) const { // pq 용
        if(price != j.price) {
            return price < j.price; // 가격 높은게 우선
        }
        return weight > j.weight; // 가격이 같다면 무게 작은게 우선
    }
} Jewel;

bool cmp(const Jewel& j1, const Jewel& j2) {
    return j1.weight < j2.weight; // sort 시 무게 낮은게 우선
}

int N, K;
long long int result;
Jewel jewelry[300000];
priority_queue<int, vector<int>, greater<>> bag;
priority_queue<Jewel> pq;

int get_jewel_price(int weight) {
    static int cur = 0;
    int price = 0;
    while(cur < N && jewelry[cur].weight <= weight) {
        pq.push(jewelry[cur++]);
    }
    if(!pq.empty()) {
        price = pq.top().price;
        pq.pop();
    }
    return price;    
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    for(int i = 0; i < N; i++) {
        int M, V;
        cin >> M >> V;
        jewelry[i] = {M, V};
    }
    sort(jewelry, jewelry + N, cmp);

    for(int i = 0; i < K; i++) {
        int C;
        cin >> C;
        bag.push(C);
    }

    while(!bag.empty()) {
        int bag_weight = bag.top();
        bag.pop();
        result += get_jewel_price(bag_weight);
    }
    cout << result;
    return 0;
}