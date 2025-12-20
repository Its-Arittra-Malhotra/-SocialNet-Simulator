#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>
#include <sstream>
#include <queue>
#include <algorithm>
using namespace std;


struct PostNode {
    int timestamp;
    string content;
    PostNode *left, *right;
    int height;

    PostNode(int t, string c) {
        timestamp = t;
        content = c;
        left = right = nullptr;
        height = 1;
    }
};

class AVLTree {
public:
    PostNode* root;
    AVLTree() { root = nullptr; }

    int height(PostNode* node) {
        if (!node) return 0;
        return node->height;
    }

    int balanceFactor(PostNode* node) {
        if (!node) return 0;
        return height(node->left) - height(node->right);
    }

    PostNode* rotateRight(PostNode* y) {
        PostNode* x = y->left;
        PostNode* T2 = x->right;
        y->left = T2;
        x->right = y;
        y->height =1 +max(height(y->left),height(y->right));
        x->height =1 +max(height(x->left),height(x->right));
        return x;
    }

    PostNode* rotateLeft(PostNode* x) {
        PostNode* y = x->right;
        PostNode* T2 = y->left;
        x->right = T2;
        y->left = x;
        x->height =1 +max(height(x->left),height(x->right));
        y->height =1 +max(height(y->left),height(y->right));
        return y;
    }

    PostNode* insert(PostNode* node, int timestamp, string content) {
        if(node == nullptr) {
            return new PostNode(timestamp, content);
        }
        if(timestamp < node->timestamp){
            node->left = insert(node->left,timestamp,content);
        }
        else if(timestamp> node->timestamp){
            node->right = insert(node->right,timestamp,content);
        }
        else{
            return node;
        }
        node->height = 1+max(height(node->left),height(node->right));

        int heavy = balanceFactor(node);

        if(heavy>1){
            int childheavy = balanceFactor(node->left);
            if(childheavy>=0){
                return rotateRight(node);
            }
            else{
                node->left = rotateLeft(node->left);
                return rotateRight(node);
            }
        }
        if(heavy<-1){
            int childheavy= balanceFactor(node->right);
            if(childheavy<=0){
                return rotateLeft(node);
            }
            else{
                node->right = rotateRight(node->right);
                return rotateLeft(node);
            }
        }
        return node; 
    }

    void addPost(int timestamp, string content) {
        root = insert(root, timestamp, content);
    }

    // reverse chronological
    void reverseInorder(PostNode* node, int& count, int N) {
        if(node==nullptr || (N!=-1 && count>=N )){
            return;
        }
        reverseInorder(node->right,count,N);
        cout<<node->content<<"\n";
        if(N!=-1)count++;
        reverseInorder(node->left,count,N);
    }

    void printRecentPosts(int N) {
        if (!root) {
            cout << "No posts\n";
            return;
        }
        int count = 0;
        reverseInorder(root, count, N);
    }
};


class Graph {
public:
    unordered_map<string, unordered_map<string,bool>> adj; 

    void addUser(const string& username) {
        if (adj.find(username) == adj.end()) {
            adj[username] = unordered_map<string,bool>();
        }
    }

    void addFriend(const string& u1, const string& u2) {
        if(adj.find(u1)==adj.end() || adj.find(u2)==adj.end()){
            cout<<"INVALID INPUT : either one or both the users are non-existent\n";
            return;
        }
        adj[u1][u2] = true;
        adj[u2][u1] = true;
        cout<<"Friendship success between "<<u1<<" and "<<u2<<"\n";
        
    }

    void listFriends(const string& username) {
        if(adj.find(username)==adj.end()){
            cout<<"INVALID INPUT : no such user exists\n";
            return;
        }
        if(adj[username].empty()){
            cout<<"User has no friends :(\n";
            return;
        }
        vector<string> friendsList;
        for(auto it=adj[username].begin();it!=adj[username].end();it++){
            friendsList.push_back(it->first);
        }
        sort(friendsList.begin(),friendsList.end());
        for(const string& friendName : friendsList){
            cout<<friendName<<"\n";
        }

    }

    void suggestFriends(const string& username, int N) {
        //count mutual friendS
        if(adj.find(username)==adj.end()){
            cout<<"INVALID INPUT : no such user exists\n";
            return;
        }
        if(adj[username].empty()){
            cout<<"User has no mutual friends :(\n";
            return;
        }
        unordered_map<string,int> mutualCount;
        for(auto it=adj[username].begin();it!=adj[username].end();it++){
            string friendName = it->first;
            for(auto it1=adj[friendName].begin();it1!=adj[friendName].end();it1++){
                string fof = it1->first;
                if(fof != username && adj[username].find(fof)==adj[username].end()){
                    mutualCount[fof]++;
                }
            }
        }
        //sort candidates
        vector<pair<string,int>> candidates;
        for(auto it=mutualCount.begin();it!=mutualCount.end();it++){
            candidates.push_back({it->first,it->second});
        }
        sort(candidates.begin(),candidates.end(),[](const pair<string,int>& a,const pair<string,int>& b){
            if(a.second != b.second){
                return a.second > b.second;
            }
            return a.first < b.first;
        });
        int printed = 0;
        for(const auto& p : candidates){
            if(printed>=N)break;
            cout<<p.first<<"\n";
            printed++;
        }
    }

    int degreesOfSeparation(const string& u1, const string& u2) {
        if(adj.find(u1)==adj.end() || adj.find(u2)==adj.end()){
            cout<<"INVALID INPUT : either one or both the users are non-existent\n";
            return -1;
        }
        if(u1 == u2){
            cout<<"same user provided\n";
            return 0;
        }
        queue<pair<string,int>> q;
        unordered_map<string,bool> visited;
        q.push({u1,0});
        visited[u1] = true;
        while (!q.empty()){
            string curr = q.front().first;
            int dist = q.front().second;
            q.pop();
            if(curr == u2){
                return dist;
            }
            for(auto it=adj[curr].begin();it!=adj[curr].end();it++){
                string neighbor = it->first;
                if(visited.find(neighbor)==visited.end()){
                    visited[neighbor] = true;
                    q.push({neighbor,dist+1});
                }
            }
        }
        cout<<"No connection found \n";
        return -1; 
    }

};


class SocialNet {
private:
    Graph graph;
    unordered_map<string, AVLTree> userPosts;
    int timestampCounter = 0;

    string toLower(string s) {
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s;
    }

public:
    void addUser(const string& username) {
        string uname = toLower(username);
        graph.addUser(uname);
        if (userPosts.find(uname) == userPosts.end()) {
            userPosts[uname] = AVLTree();
            cout<<"User added successfully\n";
        } else {
            cout << "User already exists\n";

        }

    }

    void addFriend(const string& u1, const string& u2) {
        graph.addFriend(toLower(u1), toLower(u2));
    }

    void addPost(const string& username, const string& content) {
        string uname = toLower(username);
        if (userPosts.find(uname) == userPosts.end()) {
            cout << "User does not exist\n";
            return;
        }
        timestampCounter++;
        userPosts[uname].addPost(timestampCounter, content);
        cout << "posted successfully\n";
    }

    void listFriends(const string& username) {
        graph.listFriends(toLower(username));
    }

    void suggestFriends(const string& username, int N) {
        graph.suggestFriends(toLower(username), N);
    }

    void outputPosts(const string& username, int N) {
        string uname = toLower(username);
        if (userPosts.find(uname) == userPosts.end()) {
            cout << "User not found\n";
            return;
        }
        userPosts[uname].printRecentPosts(N);
    }

    void degreesOfSeparation(const string& u1, const string& u2) {
        int d = graph.degreesOfSeparation(toLower(u1), toLower(u2));
        cout << d << "\n";
    }
};


int main() {
    ios::sync_with_stdio(true);
    cin.tie(nullptr);

    SocialNet sn;
    string command;
    cout << "Welcome to the Social Network!\n";

    while (true) {
        string line;
        if (!getline(cin, line)) break;
        if (line.empty()) continue;

        stringstream ss(line);
        ss >> command;
        if (command == "EXIT") {
            break;
        }

        else if (command == "ADD_USER") {
            string username;
            ss >> username;
            sn.addUser(username);
        } 
        else if (command == "ADD_FRIEND") {
            string u1, u2;
            ss >> u1 >> u2;
            sn.addFriend(u1, u2);
        } 

        else if (command == "ADD_POST") {
            string username;
            ss >> username;
            string content;
            getline(ss, content);
            sn.addPost(username, content);
        }
        

        else if (command == "LIST_FRIENDS") {
            string  username;
            ss >> username;
            sn.listFriends(username);
        }

        else if (command == "SUGGEST_FRIENDS") {
            string  username;
            int N;
            ss >> username;
            if (!(ss >> N)) {
                cout << "INVALID INPUT : N must be an integer\n";
            }
            else{
                sn.suggestFriends(username, N);
            }
            }

        else if (command == "OUTPUT_POSTS") {
            string username;
            int N;
            ss >> username;
            if (!(ss >> N)) {
                cout << "INVALID INPUT : N must be an integer\n";
            }
            else{
            sn.outputPosts(username, N);
            }
            }
        

        else if (command == "DEGREES_OF_SEPARATION") {
            string  u1, u2;
            ss >>  u1 >> u2; 
            sn.degreesOfSeparation(u1, u2);
        }
    }

    return 0;
}
