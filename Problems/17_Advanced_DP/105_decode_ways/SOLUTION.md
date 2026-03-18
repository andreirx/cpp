# Decode Ways - Solution

## The Core Insight

At each position, we can either:
1. Take the current digit as a single letter (1-9 maps to A-I)
2. Take current + previous digit as two-digit letter (10-26 maps to J-Z)

This is exactly Climbing Stairs with validity constraints.

### Why This is Structurally Climbing Stairs

In Climbing Stairs, you reach step i by taking either:
- A 1-step from step i-1: `dp[i] += dp[i-1]`
- A 2-step from step i-2: `dp[i] += dp[i-2]`

Both transitions are always valid. The recurrence is:
```
dp[i] = dp[i-1] + dp[i-2]   (Fibonacci)
```

In Decode Ways, the structure is identical — you "consume" either 1 or 2 characters from the
string — but each transition has a validity check:

```
If single digit is valid (1-9):  dp[i] += dp[i-1]     // "1-step"
If two digits are valid (10-26): dp[i] += dp[i-2]     // "2-step"
```

The recurrence is Fibonacci with conditional terms. When both are valid, dp[i] = dp[i-1] + dp[i-2].
When only one is valid, one term drops. When neither is valid (e.g., "00"), dp[i] = 0 and
propagation dies — there's no way to decode the string.

This mapping generalizes: any problem where you partition a sequence by consuming 1 or 2
elements at a time, with local validity checks, reduces to constrained Fibonacci.

## Recurrence Relation

```
dp[i] = ways to decode s[0:i]

If s[i-1] is '1'-'9':     // Valid single digit
    dp[i] += dp[i-1]

If s[i-2:i] is "10"-"26": // Valid two-digit
    dp[i] += dp[i-2]
```

## Base Cases

```
dp[0] = 1  // Empty string: one way (decode nothing)
dp[1] = 1  // Single char: one way IF not '0'
```

## Walkthrough Example

```
s = "226"

Initial: dp[0] = 1, dp[1] = 1 (since s[0] = '2' != '0')

i=2 (s[0:2] = "22"):
  Single '2': valid (B), dp[2] += dp[1] = 1
  Two "22": valid (V), dp[2] += dp[0] = 1
  dp[2] = 2

i=3 (s[0:3] = "226"):
  Single '6': valid (F), dp[3] += dp[2] = 2
  Two "26": valid (Z), dp[3] += dp[1] = 1
  dp[3] = 3

Answer: 3 ways ("BBF", "BZ", "VF")
```

## Handling Zeros

Zero is the tricky case:
- '0' alone is invalid (no letter for 0)
- "10", "20" are valid (J, T)
- "30", "40", etc. are invalid

```
s = "10":
  dp[0] = 1
  dp[1] = 1  (s[0] = '1')

  i=2:
    Single '0': INVALID, no contribution
    Two "10": valid (J), dp[2] += dp[0] = 1
  dp[2] = 1  // Only "J"
```

```
s = "01":
  s[0] = '0' -> return 0 immediately
```

## Algorithm Steps

```
1. If s is empty or s[0] == '0', return 0
2. dp[0] = 1, dp[1] = 1
3. For i from 2 to n:
   a. If s[i-1] != '0': dp[i] += dp[i-1]
   b. twoDigit = s[i-2:i] as integer
   c. If 10 <= twoDigit <= 26: dp[i] += dp[i-2]
4. Return dp[n]
```

## Complexity Analysis

**Time: O(n)** - single pass through string

**Space: O(n)** with array, **O(1)** with rolling variables

## Space-Optimized Solution

```cpp
int numDecodings(string s) {
    if (s.empty() || s[0] == '0') return 0;

    int prev2 = 1;  // dp[i-2]
    int prev1 = 1;  // dp[i-1]

    for (int i = 2; i <= (int)s.size(); ++i) {
        int curr = 0;

        // Single digit
        if (s[i-1] != '0') {
            curr += prev1;
        }

        // Two digits
        int two = (s[i-2] - '0') * 10 + (s[i-1] - '0');
        if (two >= 10 && two <= 26) {
            curr += prev2;
        }

        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}
```

## Edge Cases

1. **Empty string**: Return 0
2. **Leading zero**: "0123" -> 0
3. **Isolated zero**: "100" -> 0 (stuck at second '0')
4. **Valid zero pairs**: "10", "20" -> 1 each
5. **All ones**: "1111" -> Fibonacci-like growth
6. **Single digit**: "1" -> 1, "0" -> 0

## Case Analysis for Two-Digit

```
s[i-2] = '0': two-digit always invalid (00-09)
s[i-2] = '1': two-digit always valid (10-19)
s[i-2] = '2': valid if s[i-1] <= '6' (20-26)
s[i-2] >= '3': two-digit always invalid (30+)
```

## Alternative: Top-Down with Memoization

```cpp
unordered_map<int, int> memo;

int decode(string& s, int i) {
    if (i == s.size()) return 1;
    if (s[i] == '0') return 0;
    if (memo.count(i)) return memo[i];

    int ways = decode(s, i + 1);

    if (i + 1 < s.size()) {
        int two = (s[i] - '0') * 10 + (s[i+1] - '0');
        if (two <= 26) {
            ways += decode(s, i + 2);
        }
    }

    memo[i] = ways;
    return ways;
}
```

## Why This Works

The problem has optimal substructure:
- dp[i] only depends on dp[i-1] and dp[i-2]
- No need to know HOW we got to position i-1 or i-2
- Total ways = sum of ways through valid transitions

## C++ Implementation

```cpp
int numDecodings(string s) {
    if (s.empty() || s[0] == '0') return 0;

    int n = s.size();
    vector<int> dp(n + 1, 0);
    dp[0] = 1;
    dp[1] = 1;

    for (int i = 2; i <= n; ++i) {
        if (s[i-1] != '0') {
            dp[i] += dp[i-1];
        }

        int twoDigit = (s[i-2] - '0') * 10 + (s[i-1] - '0');
        if (twoDigit >= 10 && twoDigit <= 26) {
            dp[i] += dp[i-2];
        }
    }

    return dp[n];
}
```

## Decode Ways II (Follow-up)

If '*' can represent any digit 1-9:
- Single '*': 9 ways
- "1*": 9 ways (11-19)
- "2*": 6 ways (21-26)
- "*0": 2 ways (10, 20)
- "**": 15 ways (11-19 + 21-26)

Each transition multiplies by the number of valid interpretations.
