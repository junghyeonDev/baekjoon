// https://www.acmicpc.net/problem/17401
// 일하는 세포
// 분할 정복을 이용한 거듭제곱
// 오버플로우 주의

#include <iostream>
#include <vector>
#define MOD 1'000'000'007
using namespace std;
typedef vector<vector<long long>> Matrix;
int T, N, D;
Matrix identity_matrix, vessel[101], result;

Matrix matrix_multi(Matrix A, Matrix B) {
    Matrix res(N, vector<long long>(N, 0));
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            long long nij = 0;
            for(int k = 0; k < N; k++) {
                nij = (nij + A[i][k] * B[k][j]) % MOD;
            }
            res[i][j] = nij;
        }
    }
    return res;
}

Matrix matrix_power(Matrix unit, int power) {
    if(power == 0) {
        return identity_matrix;
    }
    Matrix half = matrix_power(unit, power / 2);
    if(power % 2 == 0) {
        return matrix_multi(half, half);
    } else {
        return matrix_multi(matrix_multi(half, half), unit);
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T >> N >> D;
    for(int i = 1, M; i <= T; i++) {
        Matrix matrix(N, vector<long long>(N, 0));
        cin >> M;
        for(int j = 0, from, to, cnt; j < M; j++) {
            cin >> from >> to >> cnt;
            matrix[from - 1][to - 1] = cnt;
        }
        vessel[i] = matrix;
    }
    identity_matrix.assign(N, vector<long long>(N, 0));
    for(int i = 0; i < N; i++) {
        identity_matrix[i][i] = 1;
    }
    result = vessel[1];
    for(int i = 2; i <= T; i++) {
        result = matrix_multi(result, vessel[i]);
    }
    result = matrix_power(result, D / T);
    for(int i = 1; i <= D % T; i++) {
        result = matrix_multi(result, vessel[i]);
    }
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            cout << result[i][j] << ' ';
        }
        cout << '\n';
    }
    return 0;
}