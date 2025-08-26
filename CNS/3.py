import math

# Function to check prime
def is_prime(num):
    if num < 2:
        return False
    for i in range(2, int(math.sqrt(num)) + 1):
        if num % i == 0:
            return False
    return True

# Function to compute gcd
def gcd(a, b):
    while b != 0:
        a, b = b, a % b
    return a

# Extended Euclidean Algorithm for modular inverse
def mod_inverse(e, phi):
    for d in range(1, phi):
        if (e * d) % phi == 1:
            return d
    return None

# Step 1: Generate prime pairs p, q (1 to 100)
primes = [i for i in range(1, 101) if is_prime(i)]
rsa_table = []

for p in primes:
    for q in primes:
        if p != q:
            n = p * q
            phi = (p - 1) * (q - 1)

            # Step 2: Find valid (e, d) pairs (1 to 50)
            for e in range(2, 51):
                if gcd(e, phi) == 1:  # e must be coprime with phi
                    d = mod_inverse(e, phi)
                    if d and d <= 50:
                        rsa_table.append((p, q, n, phi, e, d))

# Print some results
print("p   q   n   phi   e   d")
for row in rsa_table[:10]:  # printing only first 10 for simplicity
    print(row)

# Step 3: Demonstrate Encryption & Decryption
p, q = 7, 17
n = p * q
phi = (p - 1) * (q - 1)
e = 5
d = mod_inverse(e, phi)

plaintext = 12
cipher = pow(plaintext, e, n)      # encryption
decrypted = pow(cipher, d, n)      # decryption

print("\nExample with p=7, q=17, e=5:")
print(f"Plaintext: {plaintext}")
print(f"Ciphertext: {cipher}")
print(f"Decrypted: {decrypted}")
