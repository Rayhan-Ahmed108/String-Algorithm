#include<bits/stdc++.h>
using namespace std;

class TrieNode {
    public:
    TrieNode *children[26];
    bool isLeaf;
    TrieNode() {
        isLeaf = false;
        for(int i = 0; i < 26; i++) {
            children[i] = nullptr;
        }
    }
};
void insert(TrieNode *root, const string &key) {
    TrieNode *curr = root;
    for(auto c : key) {
        if(curr->children[c - 'a'] == nullptr) {
            TrieNode *newNode = new TrieNode();
            curr->children[c - 'a'] = newNode;
        }
            curr = curr->children[c - 'a'];
    }
    curr->isLeaf = true;
}
bool search(TrieNode *root, const string &key) {
    TrieNode *curr = root;
    for(auto c : key) {
        if(curr->children[c-'a'] == nullptr) {
            return false;
        }
        curr = curr->children[c-'a'];
    }
    return curr->isLeaf; 
}
bool prefix(TrieNode *root, const string &key) {
    TrieNode *curr = root;
    for(auto c : key) {
        if(curr->children[c-'a'] == nullptr) {
            return false;
        }
        curr = curr->children[c-'a'];
    }
    return true; 
}
int main() {
    TrieNode *root = new TrieNode();
    int n;
    cin >> n;
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(root, s);
    }
    int q;
    cin >> q;
    while(q--) {
        string s;
        cin >> s;
        if(search(root, s)) {
            cout << "YES" << endl;
        }
        else {
            cout << "NO" << endl;
        }
        if(prefix(root, s)) {
            cout << "YES" << endl;
        }
        else {
            cout << "NO" << endl;
        }
    }

}