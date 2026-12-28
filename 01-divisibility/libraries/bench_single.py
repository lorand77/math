# Factorize single large numbers with our own code and with SymPy.
# Usage: python3 bench_single.py [ours | sympy] [n ...]
import sys
import time
from pathlib import Path

from sympy import factorint

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "factorization"))
from factorization import prime_factorization

NUMBERS = [100000000000000, 999999999989, 999985999949, 1000000016000000063,
           2147483662032385529, 1000000000000000003]

name = sys.argv[1] if len(sys.argv) > 1 else "sympy"
function = {"ours": prime_factorization, "sympy": factorint}[name]
numbers = [int(n) for n in sys.argv[2:]] or NUMBERS

function(360)  # the first call can include one-time preparation
for n in numbers:
    # Repeat fast calls for at least 0.2 s and report the average time of one call.
    calls = 0
    start = time.perf_counter()
    while (elapsed := time.perf_counter() - start) < 0.2:
        result = function(n)
        calls += 1
    print(f"Python, {name}: {n}: {elapsed / calls:.7f} s, {dict(sorted(result.items()))}")
