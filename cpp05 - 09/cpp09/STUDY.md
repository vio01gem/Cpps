# CPP09 — Study Guide

## Big idea
Three small programs, each built around STL containers. The rule: **a container used
in one exercise can't be used again in another one of this module**.

```
ex00 btc        -> std::map<std::string, float>          (sorted keys + lower_bound)
ex01 RPN        -> std::stack<long double, std::list<...>> (LIFO, list underneath)
ex02 PmergeMe   -> std::vector<int>  AND  std::deque<int>  (same sort, two timings)
```
`std::stack` uses a `std::deque` underneath by default. ex02 already needs deque, so ex01
forces `std::list` as the underlying container.

## ex00 — Bitcoin Exchange (`BitcoinExchange.hpp/.cpp`)
**Subject asks:** `./btc input.txt`. Read `data.csv` (date,rate). For each `date | value` line, print `value * rate`. If the exact date is missing, use the **closest lower** date. Bad lines print an error and the program goes on.

**Key code:**
```cpp
std::map<std::string, float>::const_iterator it = data.find(date);
if (it != data.end())
    return it->second;
it = data.lower_bound(date);
if (it == data.begin())
    throw std::runtime_error("No earlier date available");
--it;
return it->second;
```
**lower_bound lookup:**
```
data:  ... 2011-01-01:0.3 | 2011-01-04:0.3 | 2011-01-07:0.32 | 2011-01-10:0.33 ...
query 2011-01-09 -> lower_bound = first key >= query = 2011-01-10
                 -> --it = 2011-01-07 (0.32)   -> "2011-01-09 => 1 = 0.32"
query before first key -> lower_bound == begin() -> "Error: No earlier date available"
query after last key  -> lower_bound == end()  -> --it = last date (2022-03-29)
```
**Trace (`./btc input.txt`):**
1. `loadData("data.csv")`: checks the header `date,exchange_rate`, then fills the map. Broken db lines are skipped silently.
2. `processInputFile`: the header must be exactly `date | value`. If not, you get the fatal `Error: Invalid header in ...` and exit 1.
3. Per line, checks run in this order: no `|`, bad date, not a number, `< 0` or `> 1000`.
4. Output: `2011-01-03 => 3 = 0.9` ... `Error: not a positive number.`, `Error: bad input => 2001-42-42`, `Error: too large a number.`

**Why it's done this way:**
- `std::map` keeps keys sorted. `YYYY-MM-DD` strings sort the same way as real dates, so string comparison works.
- `isValidDate` checks the length and dashes, then reads `year dash month dash day` with a stringstream. It rejects years `< 2009`, month and day ranges that don't exist, and Feb 29 outside leap years.
- The value is read with `ss >> float`, then `!ss.eof()` catches leftovers such as `12abc`.
- `trim(" \t\r")` handles spaces and Windows `\r`.

**Evaluator questions:**
- Why map? -> Sorted, unique keys, and `lower_bound` runs in O(log n).
- Why `lower_bound` then `--`? -> It gives the first key >= date. One step back is the closest lower one.
- `2011-02-29`? -> 2011 isn't a leap year, so you get `Error: bad input => 2011-02-29`.

**Try this:** add `2030-01-01 | 2` to the input. You get `2030-01-01 => 2 = 94231.9` (last rate 47115.93).

**Watch out:**
- Output uses the default float precision. `2021-03-01 | 1000` prints `4.51139e+07` (scientific notation). Evaluators may ask about it.
- If the input file has no `date | value` header line, the whole run stops with `Invalid header`. Valid lines don't get processed.
- `2009-01-01` passes `isValidDate` but comes before the first db date (2009-01-02), so it prints `Error: No earlier date available`.

## ex01 — Reverse Polish Notation (`RPN.hpp/.cpp`)
**Subject asks:** `./RPN "expr"`. Numbers are always < 10, operators are `+ - * /`, and any error prints `Error` on stderr.

**Key code:**
```cpp
std::stack<long double, std::list<long double> > container;
...
long double rhs = container.top();  container.pop();
long double lhs = container.top();  container.pop();
container.push(lhs - rhs);
```
**Stack trace for `"8 9 * 9 -"`:**
```
token  stack (bottom->top)
8      [8]
9      [8 9]
*      pop 9, pop 8 -> push 72   [72]
9      [72 9]
-      pop 9 (rhs), pop 72 (lhs) -> 72 - 9 -> [63]
end    size == 1 -> print 63
```
**Why it's done this way:**
- `iss >> token` splits on whitespace. Each token is either an operator or `isInt`. Anything else throws `Error: invalid token`.
- `isInt` requires the first char to be a digit, so `-3` and `+3` are refused. Values `> 9` such as `10` throw too.
- rhs is popped **first**. Order matters for `-` and `/`.
- `long double` keeps the decimals: `"1 3 /"` prints `0.333333`. Division by 0 throws.
- main: an empty result means `Error: empty expression.`, and more than 1 value left means `too many values`.

**Evaluator questions:**
- Why does `"(1 + 1)"` fail? -> `(1` is not a valid token.
- Why `std::list` under the stack? -> Deque is used by ex02, and no container may be reused.
- `"1 +"`? -> fewer than 2 values, so `Error: not enough values in the stack`.

**Try this:** `./RPN "9 9 * 9 * 9 * 9 * 9 * 9 * 9 *"` prints `4.30467e+07` (default 6-digit precision).

**Watch out:**
- Big results are printed in scientific notation (see above). The subject examples are small, but be ready to explain it.
- `push(int value)` takes an `int` while being passed a `long double`. That's harmless (0-9 only), but it's an implicit conversion. `pop/top/isEmpty/size` are never used.

## ex02 — PmergeMe (`PmergeMe.hpp/.cpp`)
**Subject asks:** sort positive ints with **Ford-Johnson (merge-insertion)**, using 2 containers. Print `Before`, `After`, and the time for each container. Handle at least 3000 numbers.

**Key code (insertion order):**
```cpp
for (size_t i = 1; i < jacobsSeq.size(); i++)
    for (size_t j = jacobsSeq[i]; j > jacobsSeq[i - 1]; j--)
        if (j < sortedPairs.size())
            insertionOrder.push_back(j);
```
**Ford-Johnson on `5 2 8 1 9`:**
```
1. pairs (small,big): (2,5) (1,8)       blackSheep = 9 (odd one out)
2. recurse on bigs [5 8]  -> mainChain [5 8]
3. reorder pairs to match mainChain: (2,5) (1,8)
4. insert pair[0].small=2 (lower_bound up to its partner 5) -> [2 5 8]
5. Jacobsthal order for the rest -> insert 1 (search only up to 8) -> [1 2 5 8]
6. insert 9 over the whole chain -> [1 2 5 8 9]
```
**Jacobsthal:** `generateJacobsSeq` gives `0 1 1 3 5 11 21 ...`. With 6 pairs, the insertion order is
`(0 first), 1, 3 2, 5 4`. Each group goes from a Jacobsthal number **down** to the previous one. Then
any leftovers above the last Jacobsthal number are inserted backwards.

**Why it's done this way:**
- `boundByPartner` runs `lower_bound(begin, partner)`. B is smaller than its partner A, so the search range stays small. That is how Ford-Johnson saves comparisons.
- The Jacobsthal order keeps each binary search on a range of about 2^k - 1, which is the best case.
- `processInput` only validates: first char must be a digit, there's `strtol` + `*end`, and `> INT_MAX` is rejected. Filling the containers happens **inside** the timer, since the subject times "data management" too.
- vector vs deque: same code. Vector is usually faster (contiguous memory). In a 3000-number run, vector took about 5.7k us and deque about 29k us.

**Evaluator questions:**
- Why recursion? -> Step 2 sorts the big elements with Ford-Johnson itself.
- Duplicates? -> Accepted. `createSortedPairs` uses a `used[]` array so each pair is matched once.
- Time unit? -> `clock()` / `CLOCKS_PER_SEC * 1e6` = microseconds (CPU time).

**Try this:** ``./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "` `` gives sorted output plus two timing lines. Then try `./PmergeMe 1 -2`, which prints the `Error: Invalid Input...` message.

**Watch out:**
- Jacobsthal indexing is shifted by one compared with the textbook version. After index 0, the code inserts `1, 3 2, 5 4, ...`. The textbook 0-based order would be `2 1, 4 3, 10..5`. The sort is still correct (tested with random sizes 1-3000, duplicates included), but a strict evaluator counting comparisons may ask.
- Each insertion first runs `lower_bound` over the whole chain to find partner A's position. Those are extra comparisons that "real" Ford-Johnson avoids by tracking positions.
- `createSortedPairs` is O(n^2) (nested loop). It's fine for 3000 numbers but worth knowing.
- `0` is accepted as input (the check is "starts with a digit"). The subject says "positive", so expect a question.

## Defense cheat sheet
- Containers: ex00 `map`, ex01 `stack` over `list`, ex02 `vector` + `deque`. None is reused.
- btc: `data.csv` must sit next to the binary. The header lines of both files are checked.
- btc values must be in [0, 1000]. Errors are `not a positive number.`, `too large a number.` and `bad input => X`.
- btc: an exact date uses `find`, otherwise `lower_bound` then `--it`. `begin()` means no earlier date.
- btc date check: `YYYY-MM-DD`, year >= 2009, real month/day, leap years handled.
- RPN: a number pushes. An operator pops rhs, then lhs, and pushes `lhs op rhs`.
- RPN: exactly 1 value must remain at the end. Every error goes to stderr and exits 1.
- RPN: tokens must be separated by spaces. Single digits only, no parentheses.
- PmergeMe: pair up, recurse on the bigs, insert the smalls in Jacobsthal order, insert the odd element last.
- Binary insertion is bounded by the partner: `lower_bound(begin, posA, B)`.
- The timers cover filling plus sorting, in microseconds via `clock()`.
- Input is validated before anything is printed. A negative, a non-number or `> INT_MAX` gives an error.
- Vector is faster than deque here (contiguous memory, cheaper random access).
