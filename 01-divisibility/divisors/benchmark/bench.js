// Same algorithm as ../divisors.py. Exact for n up to Number.MAX_SAFE_INTEGER.
function divisors(n) {
  if (!Number.isSafeInteger(n)) throw new TypeError(`n must be an integer, got ${n}`);
  if (n < 1) throw new RangeError("n must be a positive integer");

  let root = Math.floor(Math.sqrt(n));
  while (root * root > n) root--; // correct a possible rounding error

  const small = [];
  const large = [];
  for (let d = 1; d <= root; d++) {
    if (n % d === 0) {
      small.push(d);
      if (d !== n / d) large.push(n / d);
    }
  }
  return small.concat(large.reverse());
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
