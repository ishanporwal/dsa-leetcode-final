#include <unordered_map>
#include <string>

/*
make node w map for nxt
    char : node
indicator for being at end of word
*/
class Node {
public:
    std::unordered_map<char, Node*> nxt;
    bool end = false;
};

/*
Space complexity: O(n * l) where n is the number of words inserted
and l is the max length of these words
*/
class Trie {
private:
    Node* root;
public:
    /*
    init root node

    Time complexity: O(1)
    */
    Trie() {
        root = new Node();
    }
    
    /*
    iterate thru chars in words using map
    if char don't exist in order, make new node
    set it to be end

    Time complexity: O(l) where l is the length of the word being
    inserted since we have to iterate through the length of the words
    */
    void insert(std::string word) {
        Node* cur = root;
        for (auto c : word) {
            if (cur->nxt.find(c) == cur->nxt.end()) {
                cur->nxt[c] = new Node();
            }
            cur = cur->nxt[c];
        }
        cur->end = true;
    }
    
    /*
    same process as insert, return false if char
    don't exist in order
    otherwise return if we're at end (true is good)

    Time complexity: O(l) where l is the length of the word being
    searched for since we have to iterate through the length of the words
    at worst case
    */
    bool search(std::string word) {
        Node* cur = root;
        for (auto c : word) {
            if (cur->nxt.find(c) == cur->nxt.end()) {
                return false;
            }
            cur = cur->nxt[c];
        }
        return cur->end;
    }
    
    /*
    iterate thru chars in prefix
    if doesn't exist in order -> return false
    if we get to end of prefix return true

    Time complexity: O(l) where l is the length of the prefix since
    we have to iterate through the length of the prefix at worst case
    */
    bool startsWith(std::string prefix) {
        Node* cur = root;
        for (auto c : prefix) {
            if (cur->nxt.find(c) == cur->nxt.end()) {
                return false;
            }
            cur = cur->nxt[c];
        }
        return true;
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */
