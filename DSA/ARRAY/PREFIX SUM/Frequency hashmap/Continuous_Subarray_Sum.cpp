
#include <bits/stdc++.h>
using namespace std;

/*
    ============================================================
                  LEETCODE 523
                CONTINUOUS SUBARRAY SUM
    ============================================================

    PROBLEM STATEMENT:

    You are given:

    1. An integer array nums.
    2. An integer k.

    You need to check whether there exists a CONTINUOUS
    SUBARRAY of at least TWO elements whose sum is a
    multiple of k.

    In mathematical terms:

        subarray_sum % k == 0

    IMPORTANT:

    1. A subarray must contain consecutive elements.
    2. The subarray must have at least TWO elements.
    3. Its sum must be divisible by k.
    4. Return true if such a subarray exists.
       Otherwise, return false.

    EXAMPLE:

        nums = [23, 2, 4, 6, 7]
        k = 6

    Consider the subarray:

        [2, 4]

    Sum:

        2 + 4 = 6

    Since:

        6 % 6 == 0

    Answer = true.


    ============================================================
                      APPROACH
    ============================================================

    We use:

        1. PREFIX SUM
        2. MODULO OPERATION
        3. UNORDERED MAP (HASH MAP)

    ------------------------------------------------------------
    STEP 1: UNDERSTAND PREFIX SUM
    ------------------------------------------------------------

    Prefix sum means the sum of all elements from index 0
    to the current index.

    Example:

        nums = [23, 2, 4, 6, 7]

    Prefix sums:

        Index 0: 23
        Index 1: 23 + 2      = 25
        Index 2: 23 + 2 + 4  = 29
        Index 3: 23 + 2 + 4 + 6 = 35
        Index 4: 23 + 2 + 4 + 6 + 7 = 42

    Prefix sum array:

        [23, 25, 29, 35, 42]


    ------------------------------------------------------------
    STEP 2: IMPORTANT MATHEMATICAL OBSERVATION
    ------------------------------------------------------------

    Suppose two prefix sums have the same remainder
    when divided by k.

        prefix[i] % k == prefix[j] % k

    This means:

        prefix[i] - prefix[j] is divisible by k.

    WHY?

    Suppose:

        prefix[i] = 29
        prefix[j] = 23
        k = 6

    Their remainders:

        29 % 6 = 5
        23 % 6 = 5

    Both remainders are equal.

    Now subtract:

        29 - 23 = 6

    And:

        6 % 6 == 0

    The difference between two prefix sums gives
    the sum of the subarray between their indices.

    Therefore:

        nums[1 ... 2] = [2, 4]

    Its sum is 6, which is divisible by 6.

    IMPORTANT FORMULA:

        If:

            prefix[i] % k == prefix[j] % k

        Then:

            (prefix[i] - prefix[j]) % k == 0

    This is the main logic behind this solution.


    ------------------------------------------------------------
    STEP 3: WHY DO WE USE A HASH MAP?
    ------------------------------------------------------------

    We create:

        unordered_map<int, int> mp;

    The map stores:

        KEY   = Remainder
        VALUE = First index where that remainder appeared

    Example:

        mp[5] = 0

    Means remainder 5 was first encountered at index 0.

        mp[1] = 1

    Means remainder 1 was first encountered at index 1.

    WHY STORE THE FIRST OCCURRENCE?

    Because we need a subarray of at least TWO elements.

    By keeping the earliest index, we get the maximum
    possible distance between matching remainders.

    This makes it easier to satisfy the minimum length.


    ------------------------------------------------------------
    STEP 4: WHY mp[0] = -1?
    ------------------------------------------------------------

        mp[0] = -1;

    This is used to handle subarrays starting from index 0.

    Example:

        nums = [6, 6]
        k = 6

    At index 0:

        sum = 6
        rem = 6 % 6 = 0

    Remainder 0 already exists at index -1.

    Subarray length:

        0 - (-1) = 1

    Length is not sufficient, so continue.

    At index 1:

        sum = 12
        rem = 12 % 6 = 0

    Remainder 0 still has its first occurrence at -1.

    Subarray length:

        1 - (-1) = 2

    Length is at least 2.

    Therefore, return true.

    Without mp[0] = -1, we would need an additional
    condition to handle subarrays starting from index 0.


    ============================================================
                       COMPLETE CODE
    ============================================================
*/

class Solution {
public:

    bool checkSubarraySum(vector<int>& nums, int k) {

        // STEP 1:
        // Get the size of the input array.

        int n = nums.size();


        // STEP 2:
        // Create a hash map.
        //
        // Key   = Remainder of prefix sum % k.
        // Value = First index where that remainder appeared.
        //
        // We store the FIRST occurrence because we want
        // to maximize the subarray length.

        unordered_map<int, int> mp;


        // STEP 3:
        // Initialize remainder 0 at index -1.
        //
        // This helps us handle subarrays that start
        // directly from index 0.

        mp[0] = -1;


        // STEP 4:
        // Maintain the running prefix sum.

        int sum = 0;


        // STEP 5:
        // Traverse the complete array.

        for (int i = 0; i < n; i++) {

            // Calculate the prefix sum.
            //
            // This includes all elements from index 0
            // to the current index i.

            sum += nums[i];


            // STEP 6:
            // Calculate the remainder of the prefix sum.
            //
            // If two prefix sums have the same remainder,
            // their difference is divisible by k.

            int rem = sum % k;


            // STEP 7:
            // Check whether this remainder has appeared before.

            if (mp.find(rem) != mp.end()) {

                // The same remainder already exists.
                //
                // Therefore, the sum of the subarray between
                // the previous index and current index
                // is divisible by k.
                //
                // Now we only need to check its length.

                if (i - mp[rem] >= 2) {

                    // Subarray length is at least 2.
                    // Its sum is divisible by k.
                    //
                    // We found our answer.

                    return true;
                }
            }

            else {

                // STEP 8:
                // This remainder has appeared for the first time.
                //
                // Store its current index.
                //
                // We do NOT update an existing remainder.
                // We keep only its FIRST occurrence.

                mp[rem] = i;
            }
        }


        // STEP 9:
        // If no valid subarray was found,
        // return false.

        return false;
    }
};


/*
    ============================================================
                     DRY RUN
    ============================================================

    INPUT:

        nums = [23, 2, 4, 6, 7]
        k = 6

    INITIAL STATE:

        mp = {0 : -1}
        sum = 0

    ------------------------------------------------------------
    ITERATION 1: i = 0
    ------------------------------------------------------------

        nums[0] = 23

        sum = 0 + 23 = 23

        rem = 23 % 6 = 5

        Is remainder 5 present in map?

        NO.

        Store:

            mp[5] = 0

        Current map:

            0 : -1
            5 :  0


    ------------------------------------------------------------
    ITERATION 2: i = 1
    ------------------------------------------------------------

        nums[1] = 2

        sum = 23 + 2 = 25

        rem = 25 % 6 = 1

        Is remainder 1 present in map?

        NO.

        Store:

            mp[1] = 1

        Current map:

            0 : -1
            5 :  0
            1 :  1


    ------------------------------------------------------------
    ITERATION 3: i = 2
    ------------------------------------------------------------

        nums[2] = 4

        sum = 25 + 4 = 29

        rem = 29 % 6 = 5

        Is remainder 5 present in map?

        YES.

        Its first occurrence was at index 0.

        Calculate the subarray length:

            i - mp[rem]

            2 - 0 = 2

        Length is at least 2.

        Subarray:

            [2, 4]

        Sum:

            2 + 4 = 6

        Check:

            6 % 6 == 0

        ANSWER = TRUE

        Return true.


    ============================================================
                    COMPLEXITY ANALYSIS
    ============================================================

    Let:

        n = Number of elements in nums.
        k = Divisor.

    TIME COMPLEXITY:

        We traverse the array only once.

        Each hash map lookup and insertion takes
        O(1) average time.

        Therefore:

            O(n) average time.

    SPACE COMPLEXITY:

        In the worst case, we may store up to n
        different remainders.

        Therefore:

            O(min(n, |k|)) space for nonzero k.

    ============================================================
*/



class Solution {
public:
    bool checkSubarraySum(vector<int>& nums, int k) {

        int n = nums.size();

        for (int i = 0; i < n; i++) {

            int sum = 0;

            for (int j = i; j < n; j++) {

                sum += nums[j];

                // Subarray must contain at least 2 elements.
                if (j - i + 1 >= 2 && sum % k == 0) {
                    return true;
                }
            }
        }

        return false;
    }
};
