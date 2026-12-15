// 208. Implement Trie (Prefix Tree)

/**
 * n = length of words or prefix
 * N = total characters inserted
 * 
 * Time Complexity: O(n) per operation
 *  --> For each operation, we iterate through each character in the word or
 *      prefix. Since we store the children of each node with a hashmap 
 *      and since accessing a child takes O(1) time on average, adding that up
 *      gives us an O(n) time complexity
 * 
 * Space Complexity: O(N) (for storing trie nodes)
 *  --> In the worst case, every character we insert requires a new node, but
 *      words with common prefixes can share existing nodes
 * 
 * Steps:
 * Insert:
 *  1. Start at root and go through each character in the word
 *  2. If a character doesn't exist, create a new node
 *  3. Move to the next node
 *  4. Mark the last node as the end of a word
 * Search:
 *  1. Start at root and go through each character in the word
 *  2. If a character doesn't exist, word isn't in trie
 *  3. Move to the next node
 *  4. Check if the word ends at this node
 * StartsWith:
 *  1. Start at root and Iterate through each character in the prefix
 *  2. If a character doesn't exist, prefix isn't in trie
 *  3. Move to the next node
 *  4. Return true if all characters in the prefix were found
 */

#include <string>
#include <unordered_map>
using namespace std;

// Inititialize node to store its children + whether a node ends there
class TrieNode {
public:
    unordered_map<char, TrieNode*> children;
    bool endOfWord = false;
};

class Trie {
public:
    TrieNode* root;
    // Initialize the trie with an empty root node
    Trie() {
        root = new TrieNode();
    }

    /* Insert a word into trie */
    void insert(string word) {
        TrieNode* cur = root; // Start at root
        // Go through each character in the word
        for (char c : word) {
            // If a character doesn't exist, create a new node
            if (cur->children.count(c) == 0) {
                cur->children[c] = new TrieNode();
            }
            cur = cur->children[c]; // Move to the next node
        }
        cur->endOfWord = true; // Mark the last node as the end of a word
    }

    /* Return true if the entire word exists */
    bool search(string word) {
        TrieNode* cur = root; // Start at root
        // Go through each character in the word
        for (char c : word) {
            // If a character doesn't exist, word isn't in trie
            if (cur->children.count(c) == 0) {
                return false;
            }
            cur = cur->children[c]; // Move to the next node
        }
        return cur->endOfWord; // Check if the word ends at this node
    }

    /* Return true if any word starts with the prefix */
    bool startsWith(string prefix) {
        TrieNode* cur = root; // Start at root
        // Go through each character in the prefix
        for (char c : prefix) {
            // If a character doesn't exist, prefix isn't in trie
            if (cur->children.count(c) == 0) {
                return false;
            }
            cur = cur->children[c]; // Move to the next node
        }
        return true; // All characters in the prefix were found
    }
};


/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */
