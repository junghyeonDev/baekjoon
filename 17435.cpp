// https://www.acmicpc.net/problem/17435
// 합성함수와 쿼리
// 희소 배열(Sparse Table) 알고리즘, O(n) -> O(log_2(n))
// ex) 11 = 1011(2) 이므로 f_11(x) = f_8(f_2(f(x)))

#include <iostream>
using namespace std;
int M, Q;
int sparse_table[20][200000]; // n <= 500000 < 2**19

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> M;
    for(int x = 1; x <= M; x++) { // f_0(x) == sparse_table_0(x)
        cin >> sparse_table[0][x];
    }
    for(int bit = 1; bit <= 19; bit++) { // fill sparse table
        for(int x = 1; x <= M; x++) {
            sparse_table[bit][x] = sparse_table[bit - 1][sparse_table[bit - 1][x]];
        }
    }
    cin >> Q;
    for(int i = 0; i < Q; i++) {
        int n, x;
        cin >> n >> x;
        for(int bit = 0; bit < 19; bit++) {
            if(n & (1 << bit)) {
                x = sparse_table[bit][x];
            }
        }
        cout << x << '\n';
    }
    return 0;
}