// https://www.acmicpc.net/problem/1099
// 알 수 없는 문장
// dp

#include <iostream>
#include <string>
#include <algorithm>
#include <memory.h>
#define INF 51
using namespace std;
int N;
int dp[50]; // dp[idx] : sentence[idx...] 부분문자열에 대한 비용의 최솟값
int cost[50][50]; 
string sentence, word[50];

int get_cost(int idx, int word_idx) { // idx 부터 word[word_idx] 길이만큼의 부분문자열에 대한 교체 비용, 불가능하면 INF 를 리턴
    int& ret = cost[idx][word_idx];
    if(ret != -1) {
        cout << "t" << '\n';
        return ret;
    }
    string s = word[word_idx];
    if(idx + s.size() > sentence.size()) {
        return ret = INF; // 길이 초과
    }
    ret = 0;
    int cnt_alpha['z' - 'a' + 1] = {0, };
    for(int i = 0; i < s.size(); i++) {
        cnt_alpha[sentence[idx + i] - 'a']++;
        cnt_alpha[s[i] - 'a']--;
        if(sentence[idx + i] != s[i]) { // sentence 와 word 가 같지 않으면 교체 비용 추가
            ret++;
        }
    }
    for(int i = 0; i < 'z' - 'a' + 1; i++) {
        if(cnt_alpha[i] != 0) {
            return ret = INF; // 교체 불가능, 알파벳이 알맞게 대응x
        }
    }
    return ret;
}

int get_dp(int idx) {
    if(idx >= sentence.size()) {
        return 0;
    }
    int& ret = dp[idx];
    if(ret != -1) {
        return ret;
    }
    ret = INF;
    for(int i = 0; i < N; i++) { // 각 word 에 대해
        int cost = get_cost(idx, i); // 비용 계산
        if(cost == INF) { // 매칭되는 경우에 대해서만
            continue;
        }
        ret = min(ret, cost + get_dp(idx + word[i].size())); // 비용과 word 다음의 문자열에 대한 최소비용의 합으로 최솟값 갱신
    }
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    memset(cost, -1, sizeof(cost));

    cin >> sentence >> N;
    for(int i = 0; i < N; i++) {
        cin >> word[i];
    }
    int result = get_dp(0);
    cout << (result == INF ? -1 : result);
    return 0;
}