// 97. Interleaving String

/**
 * m = length of s1
 * n = length of s2
 * 
 * Time Complexity: O(m*n)
 *  --> We have 2 nested loops. The outer loop iterates through every row 
 *      and the inner loop goes through every column. 
 * Space Complexity: O(m*n)
 *  --> We're using a 2D dynamic programming table (size m+1 * n+1) to store
 *      whether the remaining characters of s1 and s2 can form the remaining 
 *      characters of s3. This space complexity could be reduced if we only 
 *      store the current and previous rows instead of the entire table.
 *
 * Steps:
 * 1. Check if lengths of s1 and s2 add up to length of s3. If not, return false
 * 2. Initialize 2D grid with false values (size m+1 * n+1)
 * 3. Set bottom right cell to true
 * 4. Iterate through grid from bottom right to top left:
 *      - If s1 character matches and cell below is true, set true
 *      - If s2 character matches and cell to right is true, set true
 * 5. Repeat for all cells
 * 5. Return dp[0][0] (whether we can form s3 from s1 and s2)
 */

#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int m = s1.size();
        int n = s2.size();
        if (m + n != s3.size()) {
            return false;
        }

        vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));
        dp[m][n] = true;

        for (int i = m; i >= 0; i--) {
            for (int j = n; j >= 0; j--) {
                if (i < m && s1[i] == s3[i + j] && dp[i + 1][j]) {
                    dp[i][j] = true;
                }
                if (j < n && s2[j] == s3[i + j] && dp[i][j + 1]) {
                    dp[i][j] = true;
                }
            }
        }
        return dp[0][0];
    }
};
