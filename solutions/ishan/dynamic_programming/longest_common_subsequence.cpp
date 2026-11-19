#include <vector>
#include <string>

class Solution {
public:
    int longestCommonSubsequence(std::string text1, std::string text2) {
        /*
        given txt1, txt2, return len longest common subseq
        longest seq of char appearing in same order
        not consec... abcde ace -> ace
        reminds me of process for Needleman-Wunsch, taking max num at every step
        just need to return len, not path
        2d dp arr where i=first i chars of text1, j=first j chars of text2
        iterate through i,j
            check if chars eql, set to prev i,j + 1
            otherwise take the max of skipping i/j
        skipping text1 or text2 char
        return last element of dp for len
        */
        int row = text1.size() + 1;
        int col = text2.size() + 1;
        std::vector<std::vector<int>> dp(row, std::vector<int>(col, 0));
        
        // iterate through all chars
        for (int i = 1; i < row; i++) {
            for (int j = 1; j < col; j++) {
                // check if matching
                if (text1[i-1] == text2[j-1]) {
                    // if matching increase score by 1
                    dp[i][j] = dp[i-1][j-1] + 1;
                }
                else {
                    // otherwise take optimal score from b4
                    dp[i][j] = std::max(dp[i][j-1], dp[i-1][j]);
                }
            }
        }
        // last element has highest score/len
        return dp[row - 1][col - 1];
    }
};

/*
Time complexity: O(r * c) where r is the number of chars in text1 and c is the number
of chars in text2. This is because we have a nested for loop doing constant work per
iteration

Space complexity: O(r * c) where r is the number of chars in text1 and c is the number
of chars in text2. This is because we're allocating a vector with these sizes + 1
in order to store all the results of the subproblems.
*/
