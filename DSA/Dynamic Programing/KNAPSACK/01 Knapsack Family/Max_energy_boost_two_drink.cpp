#include <bits/stdc++.h>
using namespace std;

/*
    Problem idea
    ------------
    At each hour, we may drink A or B. Switching from one drink to the other
    requires a one-hour rest, so after drinking A at hour i, the previous
    contributing hour can be either:
      - hour i-1, if we also drank A; or
      - hour i-2, if we switched from B and rested at hour i-1.

    The same rule applies symmetrically to B. The rest hour adds no energy.

    This file presents three equivalent dynamic-programming implementations:
      1. Memoization (top-down recursion + cache)
      2. Tabulation (bottom-up table)       <-- detailed below
      3. Space-optimized tabulation

    Each implementation uses a different class name so all versions can
    coexist in this file. In a coding platform, usually submit only one class
    named Solution.
*/

// ---------------------------------------------------------------------------
// 1) Memoization: solve(idx, drink) means the best energy obtainable from
//    hours 0..idx, where the drink at hour idx is fixed to drink.
//    drink == 0 means A, drink == 1 means B.
// ---------------------------------------------------------------------------
class SolutionMemoization {
public:
    long long solve(int idx, vector<int>& A, vector<int>& B, int drink,
                    vector<vector<long long>>& dp) {
        // No hours remain. This also handles idx == -1 or idx == -2 after
        // continuing or switching; an empty prefix contributes zero energy.
        if (idx < 0) return 0;

        // Reuse the answer if this (hour, drink) state was already computed.
        if (dp[idx][drink] != -1) return dp[idx][drink];

        if (drink == 0) {
            // Option 1: drink A this hour and A in the immediately previous
            // hour. No rest is needed when continuing the same drink.
            long long continueA = A[idx] + solve(idx - 1, A, B, 0, dp);

            // Option 2: drink A now after switching from B. Hour idx-1 is
            // the required rest hour, so continue from idx-2 with B as the
            // most recent drink in the contributing prefix.
            long long switchToA = A[idx] + solve(idx - 2, A, B, 1, dp);

            return dp[idx][drink] = max(continueA, switchToA);
        } else {
            // Symmetric choices when the drink at idx is B.
            long long continueB = B[idx] + solve(idx - 1, A, B, 1, dp);
            long long switchToB = B[idx] + solve(idx - 2, A, B, 0, dp);

            return dp[idx][drink] = max(continueB, switchToB);
        }
    }

    long long maxEnergyBoost(vector<int>& energyDrinkA,
                             vector<int>& energyDrinkB) {
        int n = energyDrinkA.size();

        // dp[i][0/1] stores the memoized answer for ending at hour i with
        // drink A/B. -1 means “not computed yet” (energy is nonnegative).
        vector<vector<long long>> dp(n, vector<long long>(2, -1));

        // The last hour can use either drink, so take the better state.
        return max(solve(n - 1, energyDrinkA, energyDrinkB, 0, dp),
                   solve(n - 1, energyDrinkA, energyDrinkB, 1, dp));
    }
};

// ---------------------------------------------------------------------------
// 2) Tabulation: bottom-up version of the same recurrence.
// ---------------------------------------------------------------------------
class SolutionTabulation {
public:
    long long maxEnergyBoost(vector<int>& A, vector<int>& B) {
        int n = A.size();

        // dp[i][0] = best energy using the first i hours (indices 0..i-1),
        //             with A consumed at the final contributing hour.
        // dp[i][1] = same definition, but with B at the final contributing
        //             hour.
        //
        // Row 0 describes an empty schedule. It has energy 0 for either
        // ending-drink state, which gives the base cases for the recurrence.
        vector<vector<long long>> dp(n + 1, vector<long long>(2, 0));

        // Fill from the smallest prefix to the full array. For prefix size i,
        // the current hour is index i-1 in A and B.
        for (int i = 1; i <= n; i++) {
            // End this prefix with A:
            // 1) Continue A from the previous hour: A[i-1] + dp[i-1][0].
            // 2) Switch from B: the immediately preceding hour is skipped
            //    for rest, so the previous useful prefix ends at i-2. When
            //    i == 1 there is no earlier hour, hence the continuation is 0.
            long long continueA = A[i - 1] + dp[i - 1][0];
            long long switchToA = A[i - 1] + (i >= 2 ? dp[i - 2][1] : 0LL);
            dp[i][0] = max(continueA, switchToA);

            // End this prefix with B, using the exact mirrored choices.
            long long continueB = B[i - 1] + dp[i - 1][1];
            long long switchToB = B[i - 1] + (i >= 2 ? dp[i - 2][0] : 0LL);
            dp[i][1] = max(continueB, switchToB);
        }

        // Either drink may be used in the final hour.
        return max(dp[n][0], dp[n][1]);
    }
};

// ---------------------------------------------------------------------------
// 3) Space optimization: only rows i-1 and i-2 are needed by the recurrence,
//    so keep those four values instead of the full O(n) table.
// ---------------------------------------------------------------------------
class SolutionSpaceOptimized {
public:
    long long maxEnergyBoost(vector<int>& A, vector<int>& B) {
        int n = A.size();

        // Before processing an hour, prevA/prevB represent the best values
        // for the prefix ending one step back; prev2A/prev2B represent the
        // prefix ending two steps back. Initially these prefixes are empty,
        // with zero energy.
        long long prevA = 0, prevB = 0;
        long long prev2A = 0, prev2B = 0;

        for (int i = 0; i < n; i++) {
            // Either keep the same drink from the previous hour, or switch
            // from the other drink and use the value from two hours back. The
            // skipped hour between them is the mandatory rest hour.
            long long currA = A[i] + max(prevA, prev2B);
            long long currB = B[i] + max(prevB, prev2A);

            // Shift the rolling window only after both current states have
            // been calculated; otherwise one update could corrupt the other.
            prev2A = prevA;
            prev2B = prevB;
            prevA = currA;
            prevB = currB;
        }

        return max(prevA, prevB);
    }
};

int main() {
    return 0;
}
