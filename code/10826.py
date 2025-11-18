# https://www.acmicpc.net/problem/10826
# 피보나치 수 4
# dp, 큰 수 연산
# python + 분할 정복 사용 https://www.acmicpc.net/problem/2749 참고

def matrix_multi(A, B):
    result = [[0, 0], [0, 0]]
    for i in range(2):
        for j in range(2):
            nij = 0
            for k in range(2):
                nij += A[i][k] * B[k][j]
            result[i][j] = nij
    return result

fib_unit = [[1, 1], [1, 0]] # 피보나치 행렬 검색
def div_conq(n):
    if n == 1: return fib_unit
    half = div_conq(n // 2)
    if n % 2 == 0: return matrix_multi(half, half)
    else: return matrix_multi(matrix_multi(half, half), fib_unit)

n = int(input())
print(div_conq(n)[1][0] if n > 0 else 0)