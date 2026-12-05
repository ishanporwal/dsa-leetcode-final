#include <vector>

class Solution {
public:
    int change(int amount, std::vector<int>& coins) {
        /*
        can use 2d dp table init to 0
        dp[i][j] is # ways to make j using first i deno
        m = idx of coins we use denominations up to
        n = amount from 0 to amount
        at every index, either use new deno in row or dont
            add dp[i-1][j] + dp[i][j-coins[i-1]]
        return dp[m][amount]

        Space complexity: O(m * amount) where m is the length of
        coins since this is the size of the dp table we're using

        Time complexity: O(m * amount) where m is the length of
        coins since we're iterating through the whole dp table
        */
        std::size_t m = coins.size();
        // create dp table with extra row/col for 0 amount
        std::vector<std::vector<std::size_t>> dp(m + 1, std::vector<std::size_t>(amount + 1,0));
        // 1 way for amount 0 regardless of avail deno
        for (std::size_t i = 0; i <= m; i++) {
            dp[i][0] = 1;
        }
        // iterate thru dp table
        for (std::size_t i = 1; i < m + 1; i++) {
            for (std::size_t j = 1; j < amount + 1; j++) {
                // dont use new deno
                dp[i][j] = dp[i-1][j];
                // use new deno
                if (j >= coins[i-1]) {
                    dp[i][j] += dp[i][j-coins[i-1]];
                }
            }
        }
        return dp[m][amount];
    }
};
