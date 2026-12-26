// Same algorithm as ../factorization.py. Exact for n up to Number.MAX_SAFE_INTEGER.
// Returns a Map {prime => exponent}, with the primes in ascending order.
function primeFactorization(n) {
  if (!Number.isSafeInteger(n)) throw new TypeError(`n must be an integer, got ${n}`);
  if (n < 2) throw new RangeError("n must be greater than 1");

  const factors = new Map();
  let p = 2;
  while (p * p <= n) {
    while (n % p === 0) {
      factors.set(p, (factors.get(p) ?? 0) + 1);
      n /= p;
    }
    p += p === 2 ? 1 : 2; // after 2, only odd numbers can be prime
  }

  if (n > 1) factors.set(n, 1);
  return factors;
}

if (require.main === module) {
  const N = Number(process.argv[2] ?? 1_000_000);

  let total = 0;
  const start = performance.now();
  for (let n = 2; n <= N; n++) total += primeFactorization(n).size;
  const elapsed = (performance.now() - start) / 1000;

  console.log(`Node.js: ${elapsed.toFixed(2)} s, ${total} distinct prime factors`);
}

module.exports = { primeFactorization };
