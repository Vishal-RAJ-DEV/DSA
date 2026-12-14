#include <bits/stdc++.h>
using namespace std;

/*
 * Problem: Replace the Smallest Substring to Make a String Balanced
 *
 * The input string contains only Q, W, E, and R, and its length is a
 * multiple of four. A string is balanced when each of these four letters
 * occurs exactly n / 4 times. In one operation, we may replace every
 * character in one chosen substring with any characters we want.
 * Return the minimum substring length that must be replaced.
 *
 * Key observation:
 * Imagine choosing a substring [left, right] to replace. Characters inside
 * that window can be changed freely, so only the characters outside it are
 * fixed. The window is sufficient if every letter appears at most n / 4
 * times outside the window. Any missing copies can then be supplied by
 * replacing characters inside the window.
 *
 * Sliding-window invariant:
 * `count[c]` stores how many copies of c remain OUTSIDE the current window.
 * Initially the window is empty, so these are the counts in the whole string.
 * As `right` grows, a character enters the replaceable window and is removed
 * from the outside counts. Whenever all four outside counts are at most the
 * target, the current window is valid. We record its length, then move `left`
 * forward to see whether a shorter valid window exists.
 *
 * Complexity: O(n) time (each pointer only moves forward) and O(1) extra
 * space, because there are only four possible characters.
 */
class Solution {
public:
    int balancedString(string s) {
        // The problem guarantees a non-empty string of Q, W, E, and R with
        // length divisible by four. Each letter must occur this many times.
        int n = s.size();
        const int target = n / 4;

        // Count the letters currently outside our candidate replacement
        // window. At the start, the window is empty, hence all letters count.
        unordered_map<char, int> count;
        for (char c : s) {
            count[c]++;
        }

        // If the whole string already has exactly the target number of each
        // letter, there is nothing to replace.
        if (count['Q'] == target && count['W'] == target &&
            count['E'] == target && count['R'] == target) {
            return 0;
        }

        int left = 0;          // Left edge of the current replacement window.
        int minLength = n;     // Best valid window found so far; n always works.

        // Expand the window one character at a time by moving `right`.
        for (int right = 0; right < n; right++) {
            // s[right] is now inside the replaceable part, so it is no longer
            // fixed outside the window and must be subtracted from that count.
            count[s[right]]--;

            // A window is valid once the fixed, outside portion has no more
            // than `target` copies of any letter. Copies below target are OK:
            // the replacement can add the required letters inside the window.
            while (left <= right &&
                   count['Q'] <= target && count['W'] <= target &&
                   count['E'] <= target && count['R'] <= target) {

                // This window can be replaced to balance the string. Keep its
                // size, then try to shrink it from the left for a better answer.
                minLength = min(minLength, right - left + 1);

                // Restore s[left] to the outside counts because it is leaving
                // the window. The next iteration checks the smaller window.
                count[s[left]]++;
                left++;
            }
        }

        return minLength;
    }
};

int main(){
    return 0;
}
