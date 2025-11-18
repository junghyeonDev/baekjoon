// https://www.acmicpc.net/problem/1044
// 팀 선발
// 중간에서 만나기
// 보통 mitm 에서 left, right 로 vector 를 사용했지만
// 본 문제에서는 동일한 sum_value 에 대해 가장 작은 bitmask 만 저장하기 위해 map 사용
// map 내부적으로 정렬된 상태를 유지하므로 lower_bound 를 사용할 수 있음

// 시행착오 : 모든 << 연산을 (1 << N) 과 같은 형식을 사용했다.
//  이때 1 은 리터럴 상수로 문제에서 필요로 하는 범위인 long long 으로 형변환해야한다.
// 참고 : 
//  cout << (1 << 30) : 1073741824
//  cout << (1 << 31) : -2147483648
//  cout << (1 << 32) : 1

#include <iostream>
#include <algorithm>
#include <cmath>
#include <map>
#define A 0
#define B 1
#define MAX 36
#define INF ((long long)1e17) // INF > 1e15 * (36/2)
using namespace std;

int N, half;
long long value[2][36]; // value[tream][player], 각 팀의 팀장이 평가한 각 선수의 가치(점수)
pair<long long, long long> result = {INF, INF};
map<long long, long long> left_half[MAX / 2 + 1], right_half[MAX / 2 + 1];

pair<long long, long long> operator+(const pair<long long, long long> &p1, const pair<long long, long long> &p2) {
    return {p1.first + p2.first, p1.second + p2.second};
}

// [from,to) 범위의 선수들에 대해 두 팀으로 나누어 vector 에 저장
// 사전순으로 앞서는 것을 출력하기 위해 player index 의 역순으로 bitmask 처리
void draft_team(int from, int to, long long bitmask) {
    if(from == to) { // bitmask 로 value 계산
        int num_A = 0;
        int player_from = (to == N ? half : 0);
        int player_to = (to == N ? N : half);
        long long sum_value = 0;
        for(int player = player_from; player < player_to; player++) {
            bool team = bitmask & ((long long)1 << (N - player - 1));
            if(team == A) {
                num_A++;
            }
            sum_value += value[team][player];
        }
        map<long long, long long> &current = (to == N ? right_half : left_half)[num_A];
        if(current.find(sum_value) == current.end()) {
            current[sum_value] = bitmask;
            return;
        }
        long long &ref = current[sum_value];
        ref = min(ref, bitmask); // 각 sum_value 에 대해 최소 bitmask 만 저장
        return;
    }
    draft_team(from + 1, to, bitmask);
    draft_team(from + 1, to, bitmask | ((long long)1 << (N - from - 1)));
}

void meet_in_the_middle() {
    half = N / 2;
    draft_team(0, half, 0);
    draft_team(half, N, 0);
    // map 은 내부적으로 정렬되어 있으므로 정렬x
    for(int num_A_left = 0; num_A_left <= half; num_A_left++) {
        // 각 팀이 half 명의 수를 갖도록 하는 right_half
        map<long long, long long> &complementary = right_half[half - num_A_left];
        if(complementary.size() == 0) { // 그러한 right_half 존재x
            continue;
        }
        for(pair<long long, long long> left : left_half[num_A_left]) {
            map<long long, long long>::iterator lb = complementary.lower_bound(-left.first);
            if(lb != complementary.end()) { // candidate 1
                pair<long long, long long> draft = left + (*lb); // left + right
                result = min(result, {abs(draft.first), draft.second});
            }
            if(lb != complementary.begin()) { // candidate 2
                lb--;
                pair<long long, long long> draft = left + (*lb); // left + right
                result = min(result, {abs(draft.first), draft.second});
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
        cin >> value[A][i];
    }
    for(int i = 0; i < N; i++) {
        cin >> value[B][i];
        value[B][i] *= -1; // 부호 변경
    }
    meet_in_the_middle();
    for(int i = 0; i < N; i++) {
        bool team = result.second & ((long long)1 << (N - i - 1));
        cout << team + 1 << ' ';
    }
    return 0;
}