#include <bits/stdc++.h>
using namespace std;

class Node{
public:
    int key; string post_content; Node *left; Node *right; int height;
    Node(int k, string s) {
        key = k; post_content = s; left = nullptr; right = nullptr; height = 1;
    }   
};

int height(Node *N) {
    if (N == nullptr)
        return 0;
    return N->height;
}

int getBalance(Node *N) {
    if (N == nullptr)
        return 0;
    return height(N->left) - height(N->right);
}

Node *rightRotate(Node *y) {
    Node *x = y->left;
    Node *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + max(height(y->left),
                height(y->right));
    x->height = 1 + (height(x->left),
                height(x->right));

    return x;
}

Node *leftRotate(Node *x) {
    Node *y = x->right;
    Node *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + max(height(x->left),
                height(x->right));
    y->height = 1 + max(height(y->left),
                height(y->right));

    return y;
}

class AVL{
    Node* head;
    Node* insert_helper(Node* node, int key, string s) { 
        if (node == nullptr)
            return new Node(key, s);

        if (key < node->key)
            node->left = insert_helper(node->left, key, s);
        else if (key > node->key)
            node->right = insert_helper(node->right, key, s);

        node->height = 1 + max(height(node->left),  
                    height(node->right));

        int balance = getBalance(node);

        if (balance > 1 && key < node->left->key)
            return rightRotate(node);

        if (balance < -1 && key > node->right->key)
            return leftRotate(node);

        if (balance > 1 && key > node->left->key) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && key < node->right->key) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }
    
    void output_posts_helper(Node* node, int& n){
        if(n==0|| node==nullptr) return;
        output_posts_helper(node->right, n);
        if (n>=1){
        cout<<node->post_content;
        n-=1;}
        output_posts_helper(node->left, n);
        return;
    }
public:
    void insert(int key, string s){
        head = insert_helper(head, key, s);
    }

    AVL(){head = nullptr;}

    void output_posts(int& n, int total_posts){
        if (n==0 || total_posts==0) return;
        if (n==-1 || n>= total_posts ) {
            output_posts_helper(head, total_posts);cout<<endl; return;
        }
        output_posts_helper(head, n); cout<<endl; return;
    }

};

struct user_node{
    string name;
    int posts_number;
    AVL posts;
    vector<string> friends;
    user_node (string _name) {name = _name; posts_number=0;}
};

int DOS(string name1, string name2, unordered_map<string, user_node*>& Map){
    if(name1 ==name2) return 0;
    queue<string> Q;
    unordered_map<string, int> dist;
    dist[name1] = 0;
    Q.push(name1);
    while(!Q.empty()){
        string cur_name = Q.front();
        Q.pop();
        for(string friends : Map[cur_name]->friends){
            if(dist.find(friends)==dist.end()){ //to check if friends is not already explored.
                if (friends == name2) return 1+dist[cur_name];
                dist[friends] = 1+ dist[cur_name];
                Q.push(friends);
            }
        }
    }
    return -1;
}

void suggest_friends(string name, int n, unordered_map<string, user_node*> Map){
    user_node* cur_user = Map[name];
    unordered_map<string, int> suggestion_map;
    for(string friend_name : cur_user->friends){
        for(string suggestion_name: Map[friend_name]->friends){
            if(suggestion_map.find(suggestion_name)==suggestion_map.end()){suggestion_map[suggestion_name] = 0;}
            suggestion_map[suggestion_name] -=1;
        }
    }
    if (suggestion_map.find(name)!=suggestion_map.end()){suggestion_map.erase(name);}
    for (string friend_name: cur_user->friends){
        if(suggestion_map.find(friend_name)!=suggestion_map.end()){suggestion_map.erase(friend_name);}
    }
    vector<pair<int, string>> suggestion_vector;
    for (const auto& pair : suggestion_map){
        suggestion_vector.push_back({pair.second, pair.first});
    }
    sort(suggestion_vector.begin(), suggestion_vector.end());
    if(n<=suggestion_vector.size()){
        for (int i=0; i<n; i++){
            cout<<suggestion_vector[i].second<<" ";
        }
    }
    else{
        for (int i=0; i<suggestion_vector.size(); i++){
            cout<<suggestion_vector[i].second<<" ";
        }
    }
    return;
};

void capitalizer(string& name){
    for (int i=0; i<name.size(); i++){
        if(name[i]>='a' && name[i] <= 'z') name[i] += 'A' - 'a';    
    }
};

int main(){
    unordered_map <string, user_node*> users_map;
    
    while (true ){
        string command; cin>>command;
        if(command=="ADD_USER"){
            string name; cin>>name; capitalizer(name);
            if (users_map.find(name)==users_map.end()){
                users_map.insert({name, new user_node(name)});
            };
        }

        else if(command=="ADD_FRIEND"){
            string friend1, friend2; cin>>friend1>>friend2; capitalizer(friend1); capitalizer(friend2);
            if(friend1 == friend2) continue;
            user_node* temp1 = users_map[friend1]; 
            user_node* temp2 = users_map[friend2];
            auto temp = find(temp1->friends.begin(), temp1->friends.end(), friend2 );
            if(temp != temp1->friends.end()) {continue;} 
            temp1->friends.push_back(temp2->name);
            temp2->friends.push_back(temp1->name);
        }

        else if(command=="LIST_FRIENDS"){
            string user_name; cin>>user_name; capitalizer(user_name);
            sort(users_map[user_name]->friends.begin(), users_map[user_name]->friends.end());
            for (string friend_name : users_map[user_name]->friends){ cout<<friend_name<<" ";}
            cout<<endl; 
        }

        else if (command=="SUGGEST_FRIENDS"){
            string name; cin>>name; capitalizer(name);
            int n; cin>>n;
            suggest_friends(name, n, users_map);
        }

        else if (command=="DEGREES_OF_SEPARATION"){
            string friend1, friend2; cin>>friend1>>friend2; capitalizer(friend1); capitalizer(friend2);
            cout<<DOS(friend1, friend2, users_map)<<endl;
        }

        else if(command=="ADD_POST"){
            string name; cin>>name; capitalizer(name);
            string post; getline(cin, post);
            post.erase(0, post.find_first_not_of(" \t\n\r\f\v"));
            user_node* cur_user = users_map[name];
            cur_user->posts_number+=1;
            cur_user->posts.insert(cur_user->posts_number, post);
        }

        else if(command=="OUTPUT_POSTS"){
            string name; cin>>name; capitalizer(name);
            int n; cin>>n;
            user_node* cur_user = users_map[name];
            cur_user->posts.output_posts(n, cur_user->posts_number);
        }

        else if(command=="STOP") { break; }

        else {cout<<"INCORRECT COMMAND ENTERED."<<endl;}
    }
};