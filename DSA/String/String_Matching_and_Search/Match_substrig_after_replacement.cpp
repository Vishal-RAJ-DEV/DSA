
#include <bits/stdc++.h>
using namespace std;

/*
    ============================================================
                    LEETCODE 2301
                  MATCH REPLACEMENT
    ============================================================

    PROBLEM STATEMENT:

    You are given two strings:

    1. s   -> A string in which we need to find a matching substring.
    2. sub -> The pattern that we want to match inside s.

    You are also given a 2D vector called mappings.

    Each mapping contains two characters:

        {old_character, replacement_character}

    This means that old_character can be replaced by
    replacement_character.

    OUR TASK:

    Check whether there exists any substring of s that can
    be converted into sub using the given mappings.

    IMPORTANT RULES:

    1. If two characters are already equal, they match directly.

    2. If two characters are different, we can match them
       only if the replacement mapping exists.

    3. We cannot use any replacement that is not provided
       in the mappings array.

    4. We can use the given mappings independently for
       every character comparison.

    ============================================================
                    APPROACH
    ============================================================

    We use:

    1. 2D Boolean Array (Character Mapping)
    2. Sliding Window

    STEP 1: CHARACTER MAPPING

    Create a 2D boolean array:

        canmake[128][128]

    canmake[a][b] = true means:

        Character 'a' from sub can be replaced by
        character 'b' from s.

    Example:

        mappings = {{'e', '3'}, {'t', '7'}};

        canmake['e']['3'] = true;
        canmake['t']['7'] = true;

    We use ASCII values of characters as array indices.

    This allows us to check whether a replacement is allowed
    in O(1) time.

    STEP 2: SLIDING WINDOW

    Suppose:

        s   = "fool3e"
        sub = "leet"

    Length of s   = 6
    Length of sub = 4

    We need to check every possible window of length 4.

        Window 1: "fool"
        Window 2: "ool3"
        Window 3: "ol3e"

    The last valid starting index is:

        n - m

    Therefore, our loop condition is:

        i <= n - m

    STEP 3: CHARACTER COMPARISON

    For every window, compare its characters with sub.

        char a = sub[j];
        char b = s[i + j];

    Here:

        a = Original character from sub.
        b = Character available in the current window.

    There are two possibilities:

    CASE 1: Characters are equal.

        a == b

        No replacement is required.

    CASE 2: Characters are different.

        a != b

        We must check whether the mapping exists:

        canmake[a][b]

        If it is false, the current window is invalid.

    CONDITION:

        if (a != b && !canmake[a][b])

    This means:

        If characters are different AND replacement
        is not allowed, reject the current window.

    If every character matches, return true.

    ============================================================
                    COMPLETE CODE
    ============================================================
*/

class Solution {
public:

    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        // STEP 1: Create a 2D Boolean Array.
        //
        // Size 128 x 128 because ASCII characters
        // have values from 0 to 127.
        //
        // Initially, all replacements are false.

        vector<vector<bool>> canmake(128, vector<bool>(128, false));


        // STEP 2: Store all allowed character replacements.
        //
        // Each mapping contains:
        //
        // p[0] = Original character from sub.
        // p[1] = Character that can replace it.
        //
        // Example:
        // mappings = {{'e', '3'}, {'t', '7'}}
        //
        // canmake['e']['3'] = true
        // canmake['t']['7'] = true
        //
        // This means 'e' can match '3'
        // and 't' can match '7'.

        for (auto& p : mappings) {

            char ch1 = p[0];
            char ch2 = p[1];

            canmake[ch1][ch2] = true;
        }


        // STEP 3: Calculate the lengths of both strings.

        int n = s.size();
        int m = sub.size();


        // STEP 4: Apply Sliding Window.
        //
        // We check every possible substring of s
        // having exactly the same length as sub.
        //
        // Last valid starting index = n - m.
        //
        // Therefore, use <= instead of <.

        for (int i = 0; i <= n - m; i++) {

            // Assume that the current window matches sub.
            //
            // If any character fails, we change it to false.

            bool isokay = true;


            // STEP 5: Compare each character of the current
            // window with the corresponding character in sub.

            for (int j = 0; j < m; j++) {

                // Original character that we want to match.
                char a = sub[j];

                // Character available in the current window.
                char b = s[i + j];


                // STEP 6: Check whether the characters match.
                //
                // CASE 1:
                // If a == b, they already match.
                //
                // CASE 2:
                // If a != b, check whether replacement
                // from a to b is allowed.
                //
                // canmake[a][b] == true means replacement
                // is allowed.
                //
                // If replacement is not allowed,
                // the current window cannot match sub.

                if (a != b && !canmake[a][b]) {

                    // Current window is invalid.
                    isokay = false;

                    // No need to check remaining characters.
                    // Move to the next window.

                    break;
                }
            }


            // STEP 7: If every character matched,
            // we found a valid substring.

            if (isokay) {
                return true;
            }
        }


        // STEP 8: If no window matches sub,
        // return false.

        return false;
    }
};


/*
    ============================================================
                    COMPLEXITY ANALYSIS
    ============================================================

    Let:

        n = Length of string s.
        m = Length of string sub.
        k = Number of mappings.

    TIME COMPLEXITY:

    1. Creating the 2D mapping array:

        O(128 * 128)

    2. Storing mappings:

        O(k)

    3. Sliding Window:

        Number of windows = n - m + 1

        Each window checks at most m characters.

        O((n - m + 1) * m)

    TOTAL TIME:

        O(128 * 128 + k + (n - m + 1) * m)

    SPACE COMPLEXITY:

        2D Boolean Array = 128 * 128

        O(128 * 128)

    Since 128 is constant, auxiliary space is O(1).

    ============================================================
*/
