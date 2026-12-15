// 494. Target Sum

/**
 * n = number of elements in nums
 * m = sum of elements in nums
 * 
 * Time Complexity: O(nm+n) 
 *  --> Without memoization on this problem, we'd have a time complexity of 
 *      O(2^n) since we have 2 decisions (add or subtract) for every element. 
 *      To get around this, we can store the previously calculated results and
 *      only calculate each unique state once. Since there are n indecies and
 *      we have at most 2m+1 possible totals, we get whats above. 
 * Space Complexity: O(nm+n) 
 *  --> Each index of the n hashmaps we use can store 2m+1 possible totals. We 
 *      also use O(n) space for the recursive call stack, but the memoization
 *      table dominates the overall space complexity. 
 * 
 * Steps:
 * 1. Initialize vector of hash maps to store results
 * 2. Start at index 0 (with a total of 0)
 * 3. If all numbers are used, return 1 if total equals target, else 0
 * 4. If the current index and total have already been calculated, return the
 *    stored result
 * 5. Recursively add and subtract the current number
 *      - Add current number then move to next
 *      - Subtract current number and move to next index
 * 6. Store the sum of both results in corresponding hashmap
 * 7. Return total number of ways to reach target
 */

#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:
    vector<unordered_map<int, int>> dp;
    int backtrack(vector<int>& nums, int target, int i, int total) {
        // Base case
        if (i == nums.size()) {
            return total == target;
        }
        // Check if already calculated
        if (dp[i].count(total) > 0) {
            return dp[i][total];
        }
        // Add or subtract current number
        int add = backtrack(nums, target, i + 1, total + nums[i]);
        int subtract = backtrack(nums, target, i + 1, total - nums[i]);

        // Store result
        dp[i][total] = add + subtract;
        return dp[i][total];
    }

    int findTargetSumWays(vector<int>& nums, int target) {
        dp = vector<unordered_map<int, int>>(nums.size());
        return backtrack(nums, target, 0, 0);
    }
};
