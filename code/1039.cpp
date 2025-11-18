// https://www.acmicpc.net/problem/1039
// 교환
// bfs

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;
int N, K, length, result = -1, max_N;
int visited[1000001];

void bfs(int start) {
    queue<pair<int,int>> q;
    q.push({start, 0});
    visited[start] = 1;
    while(!q.empty()) {
        pair<int,int> p = q.front();
        q.pop();
        int cur = p.first, depth = p.second, arr[7] = {0,};
        if(depth == K) {
            result = max(result, cur);
            continue;
        }
        for(int i = 0; i < length; i++) {
            arr[i] = cur % 10;
            cur /= 10;
        }
        for(int i = 0; i < length - 1; i++) {
            for(int j = i + 1; j < length; j++) {
                if(arr[i] == 0 && j + 1 == length) { // 100 1 -> 100(0,0 swap)
                    continue;
                }
                swap(arr[i], arr[j]);
                int next = 0, base = 1;
                for(int k = 0; k < length; k++) {
                    next += arr[k] * base;
                    base *= 10;
                }
                if(next == max_N) {
                    int possible_result = next;
                    if((K - depth - 1) % 2 != 0) { // 마지막 두 자리 swap
                        int sw = next % 100;
                        possible_result = (next - sw) + (sw % 10) * 10 + (sw / 10);
                    }
                    result = max(result, possible_result);
                }
                if(!visited[next]) {
                    visited[next] = 1;
                    q.push({next, depth + 1});
                }
                swap(arr[i], arr[j]);
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    int temp = N, base = 1;
    vector<int> v;
    while(temp) {
        length++;
        v.push_back(temp % 10);
        temp /= 10;
    }
    sort(v.begin(), v.end());
    for(int n : v) {
        max_N += n * base;
        base *= 10;
    }
    bfs(N);
    cout << result;
    return 0;
}