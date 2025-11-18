// https://www.acmicpc.net/problem/1380
// 귀걸이
// 구현, 문자열
// 오랜만에 getline 을 쓰려니 '\n' 처리에 약간 고생함

#include <iostream>
#include <string>
#include <vector>
using namespace std;
vector<string> name;
int called[101];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    int N, scenes = 0;
    while(true) {
        cin >> N;
        if(N == 0) {
            break;
        }
        name.clear();
        scenes++;
        cin.get();
        string s;
        for(int i = 0; i < N; i++) {
            getline(cin, s);
            name.push_back(s);
            called[i] = 0;
        }
        int n;
        char ab;
        for(int i = 0; i < (2 * N - 1); i++) {
            cin >> n >> ab;
            called[n - 1]++;
        }
        int res;
        for(int i = 0; i < N; i++) {
            if(called[i] == 1) {
                res = i;
                break;
            }
        }
        cout << scenes << ' ' << name[res] << '\n';
    }
    return 0;
}