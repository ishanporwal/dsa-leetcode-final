#include <unordered_map>
#include <string>

/*
create node w map for nxt
also indicate when end of word
*/
class Node {
public:
    std::unordered_map<char, Node*> nxt;
    bool end = false;
};

/*
Space complexity: O(n * l) where n is number of words inserted
and l is max length of these words
*/
class WordDictionary {
private:
    Node* root;

    /*
    dfs for searching
    iterate thru word keeping track of idx
    2 cases -> . vs normal char
    for . dfs thru all nxt options in map
    otherwise normal lookup

    Time complexity: O(l) for words without dot where l is length of word
    Worst case if O(Z) where Z is the total number of nodes in the trie
    since dots can force dfs to visit all nodes
    
    Space complexity: O(l) where l is the length of the word just for
    the recursion stack when there's dots
    */
    bool dfs(const std::string& word, int idx, Node* cur) {
        for (int i = idx; i < word.size(); i++) {
            char c = word[i];
            if (c == '.') {
                // go thru possible child nodes
                for (auto& [ch, child] : cur->nxt) {
                    // if we find the word in any return true
                    if (dfs(word, i + 1, child)) {
                        return true;
                    }
                }
                // if we don't find the word in any return false
                return false;
            }
            else {
                if (cur->nxt.find(c) == cur->nxt.end()) {
                    return false;
                }
                cur = cur->nxt[c];
            }
        }
        // make sure we're at end of word for true/false
        return cur->end;
    }
public:
    /*
    init root node for trie used for storage
    Time complexity: O(1)
    */
    WordDictionary() {
        root = new Node();
    }
    
    /*
    iterate thru chars in word using map
    if char doesn't exist in order, make new node
    set it to be end

    Time complexity: O(l) where l is the length of the word being
    inserted since we have to iterate through the length of the words
    */
    void addWord(std::string word) {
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
    iterate thru chars in word using map
    if char == . search all children using dfs

    Time complexity: O(l) for words without dot where l is length of word
    Worst case if O(Z) where Z is the total number of nodes in the trie
    since dots can force dfs to visit all nodes
    
    Space complexity: O(l) where l is the length of the word just for
    the recursion stack when there's dots
    */
    bool search(std::string word) {
        return dfs(word,0,root);
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */
