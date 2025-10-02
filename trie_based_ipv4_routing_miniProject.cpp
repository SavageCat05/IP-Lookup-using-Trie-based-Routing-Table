#include<iostream>
#include<bits/stdc++.h>
using namespace std;

class Trie{
    public:
        Trie* child[2];
        bool isEnd;
        string prefix;
        string nextHop;
        Trie(){
            this->isEnd = false;
            for(int i = 0; i < 2; i++){
                child[i] = NULL;
            }
        }
};

class RouterTrie{
    private:
        Trie* root;
    
        string ipv4_to_binary(string ip){
            string res = "";
            stringstream X(ip);
            string token;
            while(getline(X, token, '.')){
                int num = stoi(token);
                string bin = bitset<8>(num).to_string();
                res+=bin;
            }
            res.pop_back(); // to remove the extra char 
            return res;
        }
    
    public:
        RouterTrie(){
            root = new Trie(); 
        }    

        void insert(string prefix, string nextHop){
            string ip = prefix.substr(0, prefix.find('/'));
            int length = stoi(prefix.substr(prefix.find('/') + 1));
            
            string bits = ipv4_to_binary(ip);
            Trie* node = root;

            for(int i = 0; i < length; i++){
                int idx = bits[i] - '0';
                if(!node->child[idx]){
                    node->child[idx] = new Trie();
                }
                node = node->child[idx];
            }

            node->isEnd = true;
            node->prefix = prefix;
            node->nextHop = nextHop;
        }

        string search(string ip){
            string bits = ipv4_to_binary(ip);
            Trie* node = root;
            string res = "no route found";

            for(int i = 0; i < 32;i++){
                int idx = bits[i]-'0';
                if(!node->child[idx]){
                    break;
                }
                node = node->child[idx];
                if(node->isEnd){
                    res =  "path matched!: " + node->prefix + " -> next hop :" + node-> nextHop;
                }
            }
            return res;
    }
};

int main() {
    RouterTrie router;

    // Insert routing entries
    router.insert("192.168.0.0/16", "NextHopA");
    router.insert("192.168.1.0/24", "NextHopB");
    router.insert("10.0.0.0/8", "NextHopC");

    // Test lookups
    vector<string> ips = {"192.168.1.100", "192.168.2.50", "10.5.6.7", "172.16.0.1"};
    for (auto& ip : ips) {
        cout << "Destination: " << ip << " -> " << router.search(ip) << endl;
    }

    return 0;
}