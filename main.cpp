#include <bits/stdc++.h>
using namespace std;

// Each node in the Trie
struct TrieNode {
    unordered_map<char, TrieNode*> child; // children (next letters)
    bool isWord = false;                  // true if this is the end of a word
    int freq = 0;                         // frequency (how many times word added)
};

// Trie class (autocomplete structure)
class Trie {
    TrieNode* root;
public:
    Trie() : root(new TrieNode()) {}

    // Insert a word with frequency (default = 1)
    void insert(const string& word, int frequency=1){
        TrieNode* cur = root;
        for(char ch: word){
            if (!cur->child.count(ch))      // if letter not present, create new node
                cur->child[ch] = new TrieNode();
            cur = cur->child[ch];
        }
        cur->isWord = true;                 // mark end of word
        cur->freq += frequency;             // add frequency
    }

    // Find node corresponding to a prefix
    TrieNode* findPrefix(const string& prefix) const {
        TrieNode* cur = root;
        for(char ch: prefix){
            auto it = cur->child.find(ch);
            if (it == cur->child.end()) return nullptr; // prefix not found
            cur = it->second;
        }
        return cur;
    }

    // Suggest top K words that start with prefix
    vector<pair<string,int>> topK(const string& prefix, size_t k) const {
        vector<pair<string,int>> result;
        TrieNode* node = findPrefix(prefix);
        if (!node) return result; // no suggestions if prefix not found

        // Structure for storing word + frequency
        struct Item { int freq; string word; };

        // Min-heap (keeps top K by frequency)
        auto cmp = [](const Item& a, const Item& b){ return a.freq > b.freq; };
        priority_queue<Item, vector<Item>, decltype(cmp)> heap(cmp);

        // DFS traversal from prefix node
        function<void(TrieNode*, string)> dfs = [&](TrieNode* n, string cur){
            if (n->isWord){
                heap.push({n->freq, cur});
                if (heap.size() > k) heap.pop(); // keep only top K
            }
            for (auto& kv: n->child){
                dfs(kv.second, cur + kv.first);
            }
        };
        dfs(node, prefix);

        // Extract heap into result (sorted by frequency, then alphabetically)
        vector<Item> items;
        while(!heap.empty()){ 
            items.push_back(heap.top()); 
            heap.pop(); 
        }
        sort(items.begin(), items.end(), [](const Item& a, const Item& b){
            if (a.freq != b.freq) return a.freq > b.freq; // higher freq first
            return a.word < b.word;                      // tie → alphabetical
        });
        for (auto& it: items) result.push_back({it.word, it.freq});
        return result;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Trie trie;
    // Preload some words with frequency counts
    vector<pair<string,int>> words = {
        {"code",10},{"coding",8},{"coder",6},{"coffee",12},{"cooperate",5},
        {"cool",7},{"cookie",3},{"cook",9},{"coast",2},{"cat",4},{"catalog",5}
    };
    for (auto& w: words) trie.insert(w.first, w.second);

    cout << "Autocomplete (Trie + Heap)\n";
    cout << "Commands: add, suggest, quit\n";

    while(true){
        cout << "> " << flush;  // prompt for command
        string cmd; if(!(cin>>cmd)) break;

        if (cmd=="add"){
            string w; int f;
            cout << "word: " << flush; 
            cin >> w;
            cout << "frequency (int): " << flush; 
            cin >> f;
            trie.insert(w,f);
            cout << "ok\n";
        } 
        else if (cmd=="suggest"){
            string p; size_t k;
            cout << "prefix: " << flush; 
            cin >> p;
            cout << "k: " << flush; 
            cin >> k;
            auto res = trie.topK(p,k);
            if (res.empty()) cout << "No suggestions.\n";
            for (auto& [w,f]: res) cout << w << " ("<<f<<")\n";
        } 
        else if (cmd=="quit"){
            break; // exit program
        } 
        else {
            cout << "Unknown command.\n";
        }
    }
    return 0;
}
