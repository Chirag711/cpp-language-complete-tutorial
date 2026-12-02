# Capstone · Inventory ledger


Replay stock adjustments from a text file and produce a deterministic report while enforcing nonnegative balances.

[Full project source](inventory.cpp)

## Build and run

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic project/inventory.cpp -o inventory
./inventory project/sample.tsv
```


## Example result

```text
BOLT	8
NUT	7
```


## Input contract

Each line has an uppercase SKU of 1–16 ASCII letters or digits, a tab, then a signed decimal adjustment in [-1000000, 1000000]. The SKU begins with a letter. Minus is allowed but plus and surrounding spaces are rejected. LF and CRLF records are supported. Empty files yield an empty report.

Repeated SKUs update the same running quantity. The quantity cannot drop below zero after any adjustment and cannot exceed the signed 64-bit maximum. A zero balance remains visible.

## Build it in stages

Read lines with an RAII-owned stream. Split each line exactly once, validate the key, and use `std::from_chars` with an end-pointer check. Testing only successful conversion would permit a valid numeric prefix followed by invalid bytes.

Use `std::map` so an update costs O(log u) for u distinct SKUs and the printed report is sorted. Compute a candidate quantity and check it before changing the map. Keep the entire output pending until all records validate.

## Trace and test

`BOLT` receives 10 then -2, and `NUT` receives 7. The report is sorted BOLT then NUT, regardless of input order. With one negative adjustment for an unknown key, its prior value is zero and the first record fails.

For B bytes, R records, and U distinct SKUs, time is O(B + R log(U+1)) excluding any output, and storage is O(U + longest line). Try adding a lookup command or a second report ordered by quantity.
