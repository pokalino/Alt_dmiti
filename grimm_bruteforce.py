import time

def factorization(n):
    factors = set()
    for i in range(2, int(n ** 0.5) + 1):
        while n % i == 0:
            factors.add(i)
            n //= i
    if n > 1:
        factors.add(n)
    return factors


def isprime(n):
    for i in range(2, int(n ** 0.5) + 1):
        if n % i == 0:
            return 0
    return 1


def permutations(sets, cur=(), ind=0):
    res = []
    if ind == len(sets):
        res.append(cur)
    else:
        for i in sets[ind]:
            res.extend(permutations(sets, cur + (i,), ind + 1))
    return res


def grimm(l, r):
    print(f"LEFT PRIME = {l}\tRIGHT PRIME = {r}")
    sets = []

    for i in range(l + 1, r):
        sets.append(factorization(i))

    for i in permutations(sets):
        if len(set(i)) == len(i):
            print(f"\tnumbers:", *range(l + 1, r), sep='\t')
            print(f"\tfactors:", *i, sep='\t')
            break


start_time = time.time()

l = -1
r = -1

for i in range(2, 10000):
    if isprime(i):
        if l == -1:
            l = i
        elif r == -1:
            r = i
        else:
            l = r
            r = i
        grimm(l, r)

        print(f"С момента запуска прошло {time.time() - start_time} сек.\n")
