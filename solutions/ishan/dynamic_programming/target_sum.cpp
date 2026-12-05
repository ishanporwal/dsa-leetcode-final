#include <vector>
#include <unordered_map>

class Solution {
public:
    int findTargetSumWays(std::vector<int>& nums, int target) {
        /*
        can use dp table w hashmap for each row
        dp[i][j] is # ways to make sum j using first i nums

        iterate thru rows and each map
        add/subtract cur num for next row for relevant sum
        return dp[all nums][target]

        Space complexity: O(m * sum) where m is the length of nums
        and sum is the sum of nums since we have rows of maps containing
        up to 2*sum+1 elements

        Time complexity: O(m * sum) where m is length of nums and sum
        is sum of nums since we're iterating through rows of maps containing
        up to 2*sum+1 elements 
        */
        std::size_t m = nums.size();
        // dp table w hashmap per row
        std::vector<std::unordered_map<int,int>> dp(m + 1);

        // 1 way for sum 0
        dp[0][0] = 1;

        for (std::size_t i = 0; i < m; i++) {
            for (auto& [sum, sumways] : dp[i]) {
                // add
                dp[i+1][sum+nums[i]] += sumways;
                // subtract
                dp[i+1][sum-nums[i]] += sumways;
            }
        }
        return dp[m][target];
    }
};
