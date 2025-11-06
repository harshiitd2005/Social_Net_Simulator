#pragma once
#include<iostream>
#include"graph.hpp"
#include<vector>
#include<string>
#include<queue>
#include<climits>
#include<unordered_set>
#include<algorithm>
using namespace std;

void trans(string &s){
    transform(s.begin(),s.end(),s.begin(),::tolower);
}

void adduser(string s){
    string name = s;
    trans(name);
    if(users.count(name)){
        cout<<"User already present"<<endl;
        return;
    }
    users[name] = new UserGraph(name); 
}

void addfriend(string s1, string s2){
    string name1 = s1;
    string name2 = s2;
    trans(name1);
    trans(name2);

    UserGraph* u1 = findUser(name1);
    UserGraph* u2 = findUser(name2);

    if(!u1 || !u2){
        cout<<"One or More User doesn't exist"<<endl;
        return;
    }

    bool flag1 = true;

    for(auto it1: u1->friends){
        if(it1==name2){
            flag1=false;
            break;
        }
    }

    if(flag1){
        u1->friends.push_back(name2);
    }

    bool flag2 = true;
    
    for(auto it2: u2->friends){
        if(it2==name1){
            flag2=false;
            break;
        }
    }

    if(flag2){
        u2->friends.push_back(name1);
    }
}

void listfriends(string s){
    string name = s;
    trans(name);
    UserGraph* u = findUser(name);
    if(u == nullptr){
        cout<<"User doesn't exist"<<endl;
        return;
    }

    vector<string> fr = u->friends;
    sort(fr.begin(), fr.end());
    for (const auto &friendName : fr)
        cout << friendName << endl;
}


bool compareSuggestions(pair<string, int> &a, pair<string, int> &b) {
    if (a.second != b.second)
        return a.second > b.second;  // higher mutual count first
    return a.first < b.first;        // alphabetical if tie
}


void suggestfriends(string s,int N){
    if(N==0){
        return;
    }
    string name = s;
    trans(name);
    UserGraph* u = findUser(name);
    if(u==nullptr){
        cout<<"User doesn't exist"<<endl;
        return;
    }
    unordered_set<string> alr_friends;
    unordered_map<string,int> count;

    alr_friends.insert(name);

    for(auto fr : u->friends){
        alr_friends.insert(fr);
    }

    for(auto fr : u->friends){
        UserGraph* u_f = findUser(fr);
        if(u_f == nullptr) continue;

        for(auto fr_fr : u_f->friends){
            if(alr_friends.count(fr_fr)) continue;
            count[fr_fr]++;
        }
    }

    vector<pair<string,int>> suggestions(count.begin(),count.end());
    sort(suggestions.begin(),suggestions.end(),compareSuggestions);

    int suggested = 0;
    for(auto i : suggestions){
        if(N!=-1 && suggested>= N) break;
        cout<< i.first << endl;
        suggested++;
    }
}

int degreesofsep(string s1, string s2){
    string name1 = s1;
    string name2 = s2;
    trans(name1);
    trans(name2);

    if(name1 == name2)
        return 0;

    UserGraph* start = findUser(name1);
    UserGraph* target = findUser(name2);
    if(!start || !target){
        cout<<"One or More User doesn't exist"<<endl;
        return -1; // one of them doesn't exist
    }
    queue<pair<string,int>> q;
    unordered_set<string> visited;
    q.push({name1, 0});
    visited.insert(name1);

    while(!q.empty()){
        auto [curr, dist] = q.front();
        q.pop();

        UserGraph* u = findUser(curr);
        if(!u) continue; 

        for(auto &n : u->friends){
            if(n == name2)
                return dist + 1;
            if(!visited.count(n)){
                visited.insert(n);
                q.push({n, dist + 1});
            }
        }
    }
    return -1;
}


void addpost(string username,string content){
    string name = username;
    trans(name);
    UserGraph* u = findUser(name);
    if(u==nullptr){ 
        cout<<"User doesn't exist"<<endl;
        return;
    }
    postID++;
    u->posts = insert(u->posts,postID,content);
}

void outputposts(string s,int N){
    string name = s;
    trans(name);
    UserGraph* u = findUser(name);
    if(u==nullptr){ 
        cout<<"User doesn't exist"<<endl;
        return;
    }
    vector<string> output;
    int lim = N;
    if(N==-1){
        lim = INT_MAX;
    }
    recentposts(u->posts,output,lim);
    for(auto i : output){
        cout<<i<<endl;
    }
}

