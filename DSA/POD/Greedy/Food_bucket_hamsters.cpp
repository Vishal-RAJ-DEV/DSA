#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    /*
    ============================================================
    PROBLEM: Minimum Number of Food Buckets to Feed the Hamsters
    ============================================================

    We are given a string 'hamsters' containing:

        'H' -> A hamster is present.
        '.' -> An empty position.

    We need to place food buckets at empty positions so that
    every hamster has at least one bucket immediately to its
    left or right.

    Return the minimum number of buckets required.

    If it is impossible to feed every hamster, return -1.


    ============================================================
    APPROACH: GREEDY
    ============================================================

    INTUITION:

    We process the string from LEFT TO RIGHT.

    Whenever we encounter an unfed hamster, we have two choices:

        1. Place a bucket on its LEFT.
        2. Place a bucket on its RIGHT.

    GREEDY OBSERVATION:

    Always PREFER placing the bucket on the RIGHT side.

    WHY?

    Because placing a bucket on the right:
        - Feeds the current hamster.
        - May also feed the next hamster.

    Therefore, one bucket can potentially feed two hamsters.

    If placing a bucket on the right is impossible,
    we try placing it on the left.

    If neither side is available, return -1.


    ============================================================
    GREEDY ALGORITHM:
    ============================================================

    STEP 1:
        Traverse the string from left to right.

    STEP 2:
        If the current character is not 'H', skip it.

        Why?
        Because '.' represents an empty position and
        'B' represents a bucket already placed.

    STEP 3:
        Check whether the current hamster is already fed.

        If the left position contains 'B',
        the current hamster is already fed.

        So, skip it.

    STEP 4:
        Try placing a bucket on the RIGHT.

        Conditions:
            - Right position must exist.
            - Right position must be empty ('.').

        If possible:
            - Place 'B' at the right position.
            - Increment the bucket count.

    STEP 5:
        If the right position is unavailable,
        try placing a bucket on the LEFT.

        Conditions:
            - Left position must exist.
            - Left position must be empty ('.').

        If possible:
            - Place 'B' at the left position.
            - Increment the bucket count.

    STEP 6:
        If neither left nor right position is available,
        feeding the current hamster is impossible.

        Return -1.

    STEP 7:
        After processing all positions,
        return the total number of buckets.


    ============================================================
    TIME COMPLEXITY:  O(N)
    SPACE COMPLEXITY: O(1)
    ============================================================
    */


    int minimumBuckets(string hamsters) {

        // Length of the input string
        int n = hamsters.size();

        // Stores the total number of buckets placed
        int ans = 0;


        // Traverse the string from LEFT TO RIGHT
        for (int i = 0; i < n; i++) {


            // STEP 1:
            // Process only hamsters.
            //
            // '.' -> Empty position
            // 'B' -> Bucket already placed
            // 'H' -> Hamster
            //
            // Skip empty positions and existing buckets.

            if (hamsters[i] != 'H') {
                continue;
            }


            // STEP 2:
            // Check if the current hamster is already fed.
            //
            // If the previous position contains 'B',
            // the hamster can eat from its LEFT side.
            //
            // Therefore, we don't need another bucket.

            if (i > 0 && hamsters[i - 1] == 'B') {
                continue;
            }


            // STEP 3: GREEDY CHOICE
            //
            // First, try placing a bucket on the RIGHT side.
            //
            // Why RIGHT?
            // Because this bucket can potentially feed
            // both the current hamster and the next hamster.
            //
            // Conditions:
            // 1. Right position must be within the string.
            // 2. Right position must be empty ('.').

            if (i + 1 < n && hamsters[i + 1] == '.') {

                // Place bucket on the right
                hamsters[i + 1] = 'B';

                // Increase bucket count
                ans++;
            }


            // STEP 4:
            // If placing a bucket on the RIGHT is impossible,
            // try placing it on the LEFT.
            //
            // Conditions:
            // 1. Left position must exist.
            // 2. Left position must be empty ('.').

            else if (i > 0 && hamsters[i - 1] == '.') {

                // Place bucket on the left
                hamsters[i - 1] = 'B';

                // Increase bucket count
                ans++;
            }


            // STEP 5:
            // If neither the LEFT nor RIGHT position is empty,
            // the current hamster cannot be fed.
            //
            // Hence, it is impossible to feed all hamsters.

            else {
                return -1;
            }
        }


        // STEP 6:
        // Every hamster has been successfully fed.
        //
        // Return the minimum number of buckets placed.

        return ans;
    }
};