// Same algorithm as ../divisors_factorization.py. Exact for n up to Number.MAX_SAFE_INTEGER.
const { primeFactorization } = require("../../factorization/benchmark/bench.js");

function divisors(n) {
  if (!Number.isSafeInteger(n)) throw new TypeError(`n must be an integer, got ${n}`);
  if (n < 1) throw new RangeError("n must be a positive integer");
  if (n === 1) return [1]; // primeFactorization only accepts n > 1

  // Start with 1 and multiply in all the powers of one prime at a time.
  let result = [1];
  for (const [p, exponent] of primeFactorization(n)) {
    const powers = [1];
    for (let e = 1; e <= exponent; e++) powers.push(powers[e - 1] * p);

    const next = [];
    for (const d of result) for (const power of powers) next.push(d * power);
    result = next;
  }
  return result.sort((a, b) => a - b); // without a compare function, sort() compares as text
}

if (require.main === module) {
  const N = Number(process.argv[2] ?? 1_000_000);

  let total = 0;
  const start = performance.now();
  for (let n = 1; n <= N; n++) total += divisors(n).length;
  const elapsed = (performance.now() - start) / 1000;

  console.log(`Node.js: ${elapsed.toFixed(2)} s, ${total} divisors`);
}

module.exports = { divisors };
