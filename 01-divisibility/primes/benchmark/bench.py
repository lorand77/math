# Usage: python3 bench.py [N] [primes | primes_bytearray]
import importlib
import resource
import sys
import time
from pathlib import Path

N = int(sys.argv[1]) if len(sys.argv) > 1 else 100_000_000
name = sys.argv[2] if len(sys.argv) > 2 else "primes"

sys.path.insert(0, str(Path(__file__).parent.parent))
primes_up_to = importlib.import_module(name).primes_up_to

start = time.perf_counter()
primes = primes_up_to(N)
elapsed = time.perf_counter() - start

memory = resource.getrusage(resource.RUSAGE_SELF).ru_maxrss / 1024
print(f"Python ({name}): {elapsed:.2f} s, {memory:.0f} MB, {len(primes)} primes")
