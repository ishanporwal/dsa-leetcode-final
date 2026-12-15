// 1268: Search Suggestion Systems

/**
 * n = number of products
 * m = length of searchWord
 * L = maximum product length
 * 
 * Time Complexity: O(L * (n log n + m)) 
 *  --> Sorting takes O(L * n log n) time, and searching for and copying 
 *      the matching products takes O(n + m * L) time
 * Space Complexity: O(m * L + log n) 
 *  --> Stores up to 3 matching products per search character (requires O(logn)
 *      extra space). Copying search word takes O(m) space
 *
 * Steps:
 * 1. Sort products alphabetically
 * 2. Initialize left and right pointers
 * 3. Iterate through each character in searchWord
 *      Move left pointer until character matches
 *      Move right pointer until character matches
 *      Add up to 3 matching products to results
 * 4. Return results
 */

#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Solution {
public:
    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        vector<vector<string>> res;
        sort(products.begin(), products.end());

        int l = 0;
        int r = (int)products.size() - 1;

        for (int i = 0; i < searchWord.size(); i++) {
            char c = searchWord[i];
            while (l <= r) {
                if (products[l].size() <= i || products[l][i] != c) {
                    l++;
                } else if (products[r].size() <= i || products[r][i] != c) {
                    r--;
                } else {
                    break;
                }
            }

            vector<string> matches;
            int remain = r - l + 1;
            for (int j = 0; j < min(3, remain); j++) {
                matches.push_back(products[l + j]);
            }
            res.push_back(matches);
        }
        return res;
    }
};
