// https://www.acmicpc.net/problem/9369
// 암호 깨기
// 문자열

#include <iostream>
#include <string>
#include <vector>
#include <memory.h>
using namespace std;
int T, N, len, cnt_inconsistency;
string S[100], D, X;
char encr['z' + 1], decr['z' + 1];
char res_encr['z' + 1], res_decr['z' + 1];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        // init
        cnt_inconsistency = 0;
        memset(res_encr, 0, sizeof(res_encr));

        // input
        cin >> N;
        for(int i = 0; i < N; i++) {
            cin >> S[i];
        }
        cin >> D >> X;

        // check decr, encr for each string
        len = D.size();
        for(int i = 0, j; i < N; i++) {
            string &cur = S[i];
            if(cur.size() != len) {
                cnt_inconsistency++;
                continue;
            }
            memset(decr, 0, sizeof(decr));
            memset(encr, 0, sizeof(encr));
            for(j = 0; j < len; j++) {
                if((decr[cur[j]] != 0 && decr[cur[j]] != D[j]) || // inconsistency
                   (encr[D[j]] != 0 && encr[D[j]] != cur[j])) {
                    break;
                }
                decr[cur[j]] = D[j];
                encr[D[j]] = cur[j];
            }

            // inconsistency
            if(j < len) {
                cnt_inconsistency++;
                continue;
            }

            // merge encr to res_encr
            for(char c = 'a'; c <= 'z'; c++) {
                if(res_encr[c] == 0) {
                    res_encr[c] = encr[c];
                } else if(res_encr[c] != encr[c]) {
                    res_encr[c] = '?';
                }
            }
        }

        // result : "??...?"
        if(cnt_inconsistency == N) {
            cout << "IMPOSSIBLE\n";
            continue;
        }

        // res_encr -> res_decr
        memset(res_decr, '?', sizeof(res_decr));
        for(char c = 'a'; c <= 'z'; c++) {
            if('a' <= res_encr[c] && res_encr[c] <= 'z') {
                res_decr[res_encr[c]] = c;
            }
        }

        // check if there's only one mismatch
        int cnt_not_decr = 0;
        char not_decr = 1, not_encr = 1;
        for(char c = 'a'; c <= 'z'; c++) {
            if(res_encr[c] == '?' || res_encr[c] == 0) { // default value of res_encr : 0
                not_encr = c;
            }
            if(res_decr[c] == '?') { // default value of res_decr : '?'
                cnt_not_decr++;
                not_decr = c;
            }
        }
        if(cnt_not_decr == 1) {
            res_decr[not_decr] = not_encr;
        }

        // output
        for(int i = 0; i < X.size(); i++) {
            cout << res_decr[X[i]];
        }
        cout << '\n';
    }
    return 0;
}