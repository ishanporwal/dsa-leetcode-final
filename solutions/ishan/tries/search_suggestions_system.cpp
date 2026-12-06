#include <vector>
#include <string>
#include <algorithm>

class Solution {
/*
implement trie node with insertion function
lowercase english letters -> 26 options no need for map
save 3 suggestions in vector
*/
    struct Node {
        Node* children[26] = {nullptr};
        std::vector<std::string> s;
    };

    void insert(Node* root, const std::string& word) {
        // start from root
        Node* cur = root;
        // iterate thru chars searching thru children
        for (char c : word) {
            int idx = c - 'a';
            if (!cur->children[idx]) {
                cur->children[idx] = new Node();
            }
            cur = cur->children[idx];
            if (cur->s.size() < 3) {
                cur->s.push_back(word);
            }
        }
    }
public:
    std::vector<std::vector<std::string>> suggestedProducts(std::vector<std::string>& products, std::string searchWord) {
        /*
        sorting first guarantees alphabetical order
        using trie node and insert function, build trie
        go thru chars in search word, adding to vector of vectors
        that returns all suggestions

        n = len(products)
        m = max length of product
        k = len(searchWord)
        Space complexity: O(n*m^2 + k*m) since we have worst case n*m trie
        nodes, each with strings up to m, and suggestions returned are up
        to 3 strings per prefix

        Time complexity: O(n*m*log(n) + n*m^2 + k*m) since sorting takes
        n*m*log(n), building trie takes n*m^2 and searching takes k*m
        */
        std::sort(products.begin(), products.end());
        // build trie
        Node* root = new Node();
        for (const std::string& product : products) {
            insert(root, product);
        }
        // vector of vector of strings for suggestions
        std::vector<std::vector<std::string>> res;
        // go thru trie starting at root saving suggestions
        Node* cur = root;
        for (char c : searchWord) {
            int idx = c - 'a';
            // step down
            if (cur) {
                cur = cur->children[idx];
            }
            // push new suggestions
            if (cur) {
                res.push_back(cur->s);
            }
            // if no match, no suggestions
            else {
                res.push_back({});
            }
        }
        return res;
    }
};
