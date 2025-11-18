# https://www.acmicpc.net/problem/10830
# 행렬 제곱
# 분할 정복

MOD = 1000
def matrix_multi(A, B):
    result = [[0 for _ in range(n)] for _ in range(n)]
    for i in range(n):
        for j in range(n):
            nij = 0
            for k in range(n):
                nij += A[i][k] * B[k][j]
            result[i][j] = nij % MOD
    return result

def div_conq(n):
    if n == 1: return matrix
    half = div_conq(n // 2)
    if n % 2 == 0: return matrix_multi(half, half)
    else: return matrix_multi(matrix_multi(half, half), matrix)

def print_matrix(m):
    for row in m:
        for val in row:
            print(val % MOD, end=' ')
        print()

n, b = map(int, input().split())
matrix = []
for _ in range(n):
    matrix.append(list(map(int, input().split())))
print_matrix(div_conq(b))