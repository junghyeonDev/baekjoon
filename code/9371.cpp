// https://www.acmicpc.net/problem/9371
// 인코딩 좌표
// 정수론, 분할 정복을 이용한 거듭제곱, 모듈로 곱셈 역원, 페르마의 소정리
// 문제에 주어진 점화식(F,G,H) -> unit_matrix -> divide and conquer
// P : 소수 -> 페르마의 소정리 -> H0 -> y

#include <iostream>
#include <vector>
using namespace std;
typedef vector<vector<int>> Matrix;
int T, P, X;
int Ax, Bx, Cx, Kx, Nx;
int Ay, By, Cy, Ky, Ny;
Matrix identity_matrix = {{1, 0, 0, 0},
                          {0, 1, 0, 0},
                          {0, 0, 1, 0},
                          {0, 0, 0, 1}};

// from recurrence relation
Matrix unit_matrix(int K) {
    return {{0, 1, 1, 0},
            {K, 0, 0, 1},
            {1, K, 0, 0},
            {0, 0, 1, 0}};
}

// return A * B
Matrix matrix_multi(Matrix A, Matrix B) {
    Matrix res(4, vector<int>(4, 0));
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            int nij = 0;
            for(int k = 0; k < 4; k++) {
                nij += A[i][k] * B[k][j];
            }
            res[i][j] = nij % P;
        }
    }
    return res;
}

// return unit ^ power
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

// return (num ^ power) % mod
int power_mod(int num, int power, int mod) {
    if(power == 0) {
        return 1;
    }
    int half = power_mod(num, power / 2, mod);
    if(power % 2 == 0) {
        return (half * half) % mod;
    } else {
        return (((half * half) % mod) * num) % mod;
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        // input
        cin >> P;
        cin >> Ax >> Bx >> Cx >> Kx >> Nx;
        cin >> Ay >> By >> Cy >> Ky >> Ny;
        cin >> X;

        // div_conq
        Matrix matrix_X = matrix_power(unit_matrix(Kx), Nx - 1);
        Matrix matrix_Y = matrix_power(unit_matrix(Ky), Ny - 1);
        // px,qx 에 대해 x = (px + H0 * qy) % P
        int px = (matrix_X[0][0] * Ax + matrix_X[0][1] * Bx + matrix_X[0][2] * Cx) % P, qx = matrix_X[0][3] % P;
        int py = (matrix_Y[0][0] * Ay + matrix_Y[0][1] * By + matrix_Y[0][2] * Cy) % P, qy = matrix_Y[0][3] % P;
        
        // corner case
        if(qx == 0) { // x, H0 independent
            if(qy == 0) { // y also independent of H0
                cout << py << '\n';
            } else { // y, H0 dependent -> multiple answer
                cout << "UNKNOWN" << '\n';
            }
            continue;
        }

        // general case
        int mod_inverse = power_mod(qx, P - 2, P); // 페르마 소정리
        int H0 = ((X - px + P) * mod_inverse) % P;
        cout << (py + H0 * qy) % P << '\n';
    }
    return 0;
}