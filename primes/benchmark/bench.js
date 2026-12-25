// Same algorithm as ../primes.py. Usage: node bench.js [N]
function primesUpTo(N) {
  if (!Number.isSafeInteger(N)) throw new TypeError(`N must be an integer, got ${N}`);
  if (N < 2) return [];

  // A Uint8Array uses 1 byte per number.
  const isPrime = new Uint8Array(N + 1).fill(1);
  isPrime[0] = 0;
  isPrime[1] = 0;

  for (let p = 2; p * p <= N; p++) {
    if (isPrime[p]) {
      for (let multiple = p * p; multiple <= N; multiple += p) isPrime[multiple] = 0;
    }
  }

  const primes = [];
  for (let i = 2; i <= N; i++) if (isPrime[i]) primes.push(i);
  return primes;
}

if (require.main === module) {
  const N = Number(process.argv[2] ?? 100_000_000);

  const start = performance.now();
  const primes = primesUpTo(N);
  const elapsed = (performance.now() - start) / 1000;

  const memory = process.resourceUsage().maxRSS / 1024;
  console.log(`Node.js: ${elapsed.toFixed(2)} s, ${memory.toFixed(0)} MB, ${primes.length} primes`);
}

module.exports = { primesUpTo };
