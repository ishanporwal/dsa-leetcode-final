#include <vector>
#include <string>

class Solution {
public:
    bool isInterleave(std::string s1, std::string s2, std::string s3) {
        /*
        n chars in s1, m chars in s2
        dp arr with dimensions m + 1, n + 1 initial all false
        dp[i][j] --> first i char of s1 + first j char of s2
        can mix to firm first i + j char of s3
        iterate thru, if next s1 char == next s3 char -> true
        if next s2 char == next s3 char -> true

        Time complexity: O(m*n) where m is the length of s1 and n
        is the length of s2 since we have to iterate through the
        m x n dp table.
        Space complexity: O(m*n) where m si the length s1 and n
        is the length of s2 since we have to store the m x n
        dp table.
        */
        // check lengths first
        int m = s1.size();
        int n = s2.size();
        if (m + n != s3.size()) {
            return false;
        }
        // fill in dp table with false set top left to true since it's valid
        std::vector<std::vector<bool>> dp(m + 1, std::vector<bool>(n + 1, false));
        dp[0][0] = true;
        // iterate through table
        for (int i = 0; i < m + 1; i++) {
            for (int j = 0; j < n + 1; j++) {
                // check if s3 char matches s1
                if (i > 0 && s1[i-1] == s3[i+j-1] && dp[i-1][j]) {
                    dp[i][j] = true;
                }
                // check if s3 char matches s2
                if (j > 0 && s2[j-1] == s3[i+j-1] && dp[i][j-1]) {
                    dp[i][j] = true;
                }
            }
        }
        return dp[m][n];
    }
};
