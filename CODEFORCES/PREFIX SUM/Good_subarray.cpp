
#include <bits/stdc++.h>
using namespace std;

/*
    PROBLEM: Codeforces C. Good Subarrays

    We are given an array containing digits from 0 to 9.

    A subarray is called GOOD if:

        Sum of elements = Length of subarray

    Mathematically:

        a[l] + a[l+1] + ... + a[r] = r - l + 1

    We need to count the total number of good subarrays.


    ---------------------------------------------------------
    APPROACH: PREFIX SUM + HASHING
    ---------------------------------------------------------

    STEP 1: UNDERSTAND THE MATHEMATICAL OBSERVATION

    Original condition:

        Subarray Sum = Subarray Length

    Rearrange it:

        Subarray Sum - Subarray Length = 0

    We can subtract 1 from every element of the array.

    Let:

        b[i] = a[i] - 1

    Now the condition becomes:

        b[l] + b[l+1] + ... + b[r] = 0

    Therefore, our original problem is converted into:

        COUNT THE NUMBER OF ZERO-SUM SUBARRAYS.


    ---------------------------------------------------------
    STEP 2: PREFIX SUM INTUITION
    ---------------------------------------------------------

    Define prefix sum as:

        prefix[i] = b[0] + b[1] + ... + b[i]

    Sum of subarray from l to r:

        prefix[r] - prefix[l-1]

    For a zero-sum subarray:

        prefix[r] - prefix[l-1] = 0

    Therefore:

        prefix[r] = prefix[l-1]

    IMPORTANT OBSERVATION:

    If the same prefix sum appears multiple times,
    the elements between those occurrences form
    a zero-sum subarray.

    We use an unordered_map to store the frequency
    of every prefix sum.


    ---------------------------------------------------------
    STEP 3: WHY mp[0] = 1?
    ---------------------------------------------------------

    Initially, the prefix sum is zero.

    We consider an empty prefix before the array starts.

    mp[0] = 1 means:

        Zero prefix sum has already occurred once.

    This allows us to count subarrays that start
    from index 0.


    ---------------------------------------------------------
    STEP 4: PROCESS EVERY ELEMENT
    ---------------------------------------------------------

    For every digit:

    1. Subtract 1 from the digit.
    2. Add the transformed value to the prefix sum.
    3. Check how many times this prefix sum
       has appeared previously.
    4. Add that frequency to our answer.
    5. Increase the frequency of the current prefix sum.

    Why do we add mp[prefix] to ans?

    Because every previous occurrence of the same
    prefix sum represents one zero-sum subarray
    ending at the current index.


    ---------------------------------------------------------
    DRY RUN
    ---------------------------------------------------------

    Original array:

        1  2  0

    Transformed array (subtract 1):

        0  1 -1

    Initially:

        prefix = 0
        ans = 0
        mp = {0 : 1}

    INDEX 0: VALUE = 0

        prefix = 0 + 0 = 0

        mp[0] = 1

        ans = 0 + 1 = 1

        Update frequency:

        mp[0] = 2

        Found subarray: [1]


    INDEX 1: VALUE = 1

        prefix = 0 + 1 = 1

        mp[1] = 0

        ans = 1 + 0 = 1

        Update frequency:

        mp[1] = 1

        No new good subarray.


    INDEX 2: VALUE = -1

        prefix = 1 + (-1) = 0

        mp[0] = 2

        ans = 1 + 2 = 3

        Update frequency:

        mp[0] = 3

        Found subarrays:

        [2, 0]
        [1, 2, 0]


    FINAL ANSWER = 3


    ---------------------------------------------------------
    TIME AND SPACE COMPLEXITY
    ---------------------------------------------------------

    Time Complexity:

        O(n) average

        We traverse the array once.
        Hash map insertion and lookup take O(1) average.

    Space Complexity:

        O(n)

        In the worst case, the hash map stores O(n)
        distinct prefix sums.

    We use long long for the answer because the maximum
    number of subarrays can be:

        n * (n + 1) / 2

    This can exceed the range of int.
*/

void solve() {

    // Read the size of the array.
    int n;
    cin >> n;

    // The array is given as a string of decimal digits.
    // Example: "120" represents [1, 2, 0].
    string s;
    cin >> s;

    // Stores the frequency of every prefix sum.
    // Key   = Prefix sum
    // Value = Number of times that prefix sum occurred.
    unordered_map<int, long long> mp;

    // Stores the total number of good subarrays.
    long long ans = 0;

    // Maintains the running prefix sum
    // of the transformed array.
    int prefix = 0;

    // Initially, an empty prefix has sum zero.
    // This helps count subarrays starting from index 0.
    mp[0] = 1;

    // Traverse every element of the string.
    for (int i = 0; i < n; i++) {

        // Convert the character into an integer digit.
        // Subtract 1 to transform the original array.
        //
        // Example:
        // '1' - '0' = 1
        // 1 - 1 = 0
        //
        // '2' - '0' = 2
        // 2 - 1 = 1
        //
        // '0' - '0' = 0
        // 0 - 1 = -1

        int value = (s[i] - '0') - 1;

        // Update the running prefix sum.
        prefix += value;

        // If this prefix sum has appeared before,
        // each previous occurrence creates one
        // zero-sum subarray ending at index i.
        //
        // Therefore, add its frequency to the answer.
        ans += mp[prefix];

        // Store the current prefix sum for
        // future subarray calculations.
        mp[prefix]++;
    }

    // Print the total number of good subarrays.
    cout << ans << '\n';
}

int main() {

    // Faster input/output for competitive programming.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Number of test cases.
    int t;
    cin >> t;

    // Process every test case independently.
    while (t--) {
        solve();
    }

    return 0;
}
