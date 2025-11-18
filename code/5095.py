# https://www.acmicpc.net/problem/5095
# Matrix Powers
# 분할 정복을 이용한 거듭제곱

def matrix_multi(A, B):
    res = [[0 for _ in range(N)] for _ in range(N)]
    for i in range(N):
        for j in range(N):
            nij = 0
            for k in range(N):
                nij += A[i][k] * B[k][j]
            res[i][j] = nij % M
    return res

def matrix_power(unit, n):
    if n == 1: return unit
    half = matrix_power(unit, n // 2)
    if n % 2 == 0: return matrix_multi(half, half)
    else: return matrix_multi(matrix_multi(half, half), unit)

while True:
    N,M,P = map(int,input().split())
    if N == M == P == 0: break
    mat = [list(map(int,input().split())) for _ in range(N)]
    for row in matrix_power(mat, P):
        print(*row)
    print()