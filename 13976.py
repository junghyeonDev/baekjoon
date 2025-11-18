# https://www.acmicpc.net/problem/13976
# 타일 채우기 2
# 분할 정복
# python + 분할 정복 사용 https://www.acmicpc.net/problem/2749 참고

MOD = 1000000007
def matrix_multi(A, B):
    result = [[0, 0], [0, 0]]
    for i in range(2):
        for j in range(2):
            nij = 0
            for k in range(2):
                nij += A[i][k] * B[k][j]
            result[i][j] = (nij + MOD) % MOD
    return result

unit = [[1, 0], [0, 1]]
rel = [[4, -1], [1, 0]] # 점화식(recurrence relation)에서 도출
def div_conq(n):
    if n == 0: return unit
    if n == 1: return rel
    half = div_conq(n // 2)
    if n % 2 == 0: return matrix_multi(half, half)
    else: return matrix_multi(matrix_multi(half, half), rel)

n = int(input())
if n % 2 == 0:
    matrix = div_conq(n // 2 - 1)
    print((matrix[0][0] * 3 + matrix[0][1] * 1) % MOD)
else:
    print(0)