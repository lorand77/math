import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent.parent))
from factorization import prime_factorization

N = int(sys.argv[1]) if len(sys.argv) > 1 else 1_000_000

total = 0
start = time.perf_counter()
for n in range(2, N + 1):
    total += len(prime_factorization(n))
elapsed = time.perf_counter() - start

print(f"Python: {elapsed:.2f} s, {total} distinct prime factors")
