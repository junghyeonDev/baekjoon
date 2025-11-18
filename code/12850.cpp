// https://www.acmicpc.net/problem/12850
// 본대 산책2
// 그래프 이론 + 분할 정복
// 분대 산책(12849번) : 그래프 이론 + dp

#include <iostream>
#include <vector>
#define MOD 1000000007
#define ll long long
using namespace std;
typedef vector<vector<ll>> matrix;

int D, result, initial[8] = {1, 0, 0, 0, 0, 0, 0, 0};
matrix Xn;
const matrix X = { // An = X * An-1 (행렬곱셈)
    {0, 1, 1, 0, 0, 0, 0, 0},
    {1, 0, 1, 1, 0, 0, 0, 0},
    {1, 1, 0, 1, 1, 0, 0, 0},
    {0, 1, 1, 0, 1, 1, 0, 0},
    {0, 0, 1, 1, 0, 1, 0, 1},
    {0, 0, 0, 1, 1, 0, 1, 0},
    {0, 0, 0, 0, 0, 1, 0, 1},
    {0, 0, 0, 0, 1, 0, 1, 0}
};

matrix operator* (const matrix &A, const matrix &B) {
    matrix C(8, vector<ll>(8)); // {{0} * 8} * 8
    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            for(int k = 0; k < 8; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
            C[i][j] %= MOD;
        }
    }
    return C;
}

matrix div_conq(int n) {
    if(n == 1) {
        return X;
    }
    matrix half = div_conq(n / 2);
    if(n % 2 == 0) {
        return half * half; // operator*
    }
    return half * half * X; // operator*
}


int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);
    
    cin >> D;
    Xn = div_conq(D);
    for(int i = 0; i < 8; i++) {
        result = (result + initial[i] * Xn[0][i]) % MOD;
    }
    cout << result;
    return 0;
}