import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent.parent))
from divisors_factorization import divisors

N = int(sys.argv[1]) if len(sys.argv) > 1 else 1_000_000

total = 0
start = time.perf_counter()
for n in range(1, N + 1):
    total += len(divisors(n))
elapsed = time.perf_counter() - start

print(f"Python: {elapsed:.2f} s, {total} divisors")
