// 211. Design Add and Search Words Data Structure

/**
 * n = length of the word
 * N = total characters inserted
 * d = num wildcards 
 * 
 * Time Complexity:
 *  --> addWord: O(n) (iterate through each character)
 *  --> search: O(n * 26^d) (each wildcard can branch into 26 paths)
 *
 * Space Complexity: O(N) (for storing trie nodes)
 *  --> Search uses O(n) extra space for recursion
 * 
 * Steps:
 * addWord:
 * 1. Start at root
 * 2. Iterate through each character
 * 3. Create a new node if character does not exist
 * 4. Move to child node
 * 5. Mark last node as end of word
 *
 * search:
 * 1. Start at root
 * 2. Iterate through each character:
 *      - If character is '.', recursively search all children
 *      - Otherwise, move to child node, or return false
 * 3. Return whether last node is end of word
 */

#include <string>
using namespace std;

struct TrieNode {
    TrieNode* children[26] = {};
    bool word = false;
};

class WordDictionary {
public:
    TrieNode* root;
    WordDictionary() {
        root = new TrieNode();
    }

    void addWord(string word) {
        TrieNode* cur = root;
        for (char c : word) {
            int index = c - 'a';
            if (cur->children[index] == nullptr) {
                cur->children[index] = new TrieNode();
            }
            cur = cur->children[index];
        }
        cur->word = true;
    }

    bool dfs(int j, TrieNode* cur, string word) {
        for (int i = j; i < word.size(); i++) {
            char c = word[i];
            if (c == '.') {
                for (int k = 0; k < 26; k++) {
                    if (cur->children[k] != nullptr) {
                        if (dfs(i + 1, cur->children[k], word)) {
                            return true;
                        }
                    }
                }
                return false;
            } else {
                int index = c - 'a';
                if (cur->children[index] == nullptr) {
                    return false;
                }
                cur = cur->children[index];
            }
        }
        return cur->word;
    }
    bool search(string word) {
        return dfs(0, root, word);
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */