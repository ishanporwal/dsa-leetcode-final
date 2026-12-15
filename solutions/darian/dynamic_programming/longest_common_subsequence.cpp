// 1143. Longest Common Subsequence

/**
 * m = length of text1
 * n = length of text2
 * 
 * Time Complexity: O(m*n) 
 *  --> We have 2 nested loops. The first iterates though every character in 
 *      text1, and the second iterates through every character in text2. Since
 *      each comparison takes O(1) time, we get a complexity of O(mn).
 * Space Complexity: O(m*n) 
 *  --> We're using a 2D dynamic programming table (size m+1 * n+1) to store
 *      values we've previously calculated. We include an additional row to 
 *      account for base cases where one of the strings is empty. This space
 *      complexity could be reduced if we only store the current and previous 
 *      rows instead of the entire table. 
 *
 * Steps:
 * 1. Get length of both strings
 * 2. Initialize 2D grid with all 0s (size m+1 * n+1)
 * 3. Iterate through grid: Start from bottom right and work up 
 * 4. Compare the characters at text1[i] and text2[j]: 
 *      - If characters match, add 1 to diagonal value
 *      - If characters don't match, skip 1 character (take max of the value
 *        to the right and below)
 * 5. Repeat until every cell is calculated
 * 6. Return dp[0][0] (length of subsequence)
 */

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        // Initialize 2D grid with all 0s
        int m = text1.size();
        int n = text2.size();

        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0)); 

        // Iterate through grid: Start from bottom right and work up 
        for (int i = m - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                // If characters match, add 1 to diagonal value
                if (text1[i] == text2[j]) {
                    dp[i][j] = 1 + dp[i + 1][j + 1];
                }
                // If characters don't match, skip 1 character
                    // choose whichever option gives longer sequence
                else {
                    dp[i][j] = max(dp[i][j + 1], dp[i + 1][j]);
                }
            }
        }
        return dp[0][0]; // Return top left cell
