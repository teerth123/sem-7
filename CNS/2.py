import math

def affine_encrypt(a, b, p):
    return (a * p + b) % 26

def is_valid_key(a, b):
    return math.gcd(a, 26) == 1  

print("Valid (a,b) pairs where 1 <= a,b <= 50:")
valid_pairs = []
for a in range(1, 51):
    for b in range(1, 51):
        #for p in range(1, 101)
        if is_valid_key(a, b):
            valid_pairs.append((a, b))

print(valid_pairs)  

a, b = 5, 7
print(f"\nTable for a={a}, b={b}:")
for p in range(0, 101):
    c = affine_encrypt(a, b, p)
    print(f"p={p} -> c={c}")
