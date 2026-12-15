// 518. Coin Change II

/**
 * n = target amount
 * m = number of coin denominations
 * 
 * Time Complexity: O(n*m) 
 *  --> We have 2 nested loops. The outer loop iterates through every coin 
 *      denomination, and the inner loop goes through at most n possible 
 *      amounts
 * Space Complexity: O(n) 
 *  --> I was able to get the space complexity down to O(n), but approaching 
 *      this problem more traditionally with a 2D dynamic programing table would
 *      result in a space complexity of O(mn). Since we only need the previously 
 *      calculated values to determine the next value, we can update a single 
 *      vector in place rather than store the entire table. 
 * 
 * Steps:
 * 1. Initialize 1D vector of size amount + 1 with all 0s
 * 2. Set dp[0] = 1 (Theres only one way to make amount 0)
 * 3. Iterate through each coin
 * 4. Iterate through each possible amount:
 *      Add dp[amount - coin] to dp[amount]
 * 5. Repeat until all coins are processed
 * 6. Return dp[amount] (total number of combinations)
 */

#include <vector>
using namespace std;

class Solution {
public:
    int change(int amount, vector<int>& coins) {
        vector<int> dp(amount + 1, 0);
        dp[0] = 1;
        for (int coin : coins) {
            for (int a = coin; a <= amount; a++) {
                dp[a] = dp[a] + dp[a - coin];
            }
        }
        return dp[amount];
    }
};
