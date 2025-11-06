#pragma once
#include"avl.hpp"
#include<string>
#include<vector>
#include<unordered_map>
#include<ctime>
using namespace std;

class UserGraph{
    public:
        string name;
        vector<string> friends;
        AVL* posts;

        UserGraph(string s){
            name = s;
            posts = nullptr;
    }
};

unordered_map<string,UserGraph*> users;
int postID = 0;

UserGraph* findUser(string s){
    auto it = users.find(s);
    if(it==users.end()){
        return nullptr;
    }
    return it->second;
} 

