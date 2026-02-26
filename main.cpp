#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>

#include "graph.hpp"
#include "avl.hpp"

using namespace std;

class SocialNet
{
private:
    Graph graph;
    vector<AVLTree> user_posts;
    unordered_map<string, int> users_encrypt;
    vector<string> users_decrypt;
    long long timer = 0;

    string to_lower(string &name)
    {
        string s = name;
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s;
    }

    static bool c_sort(const string &a, const string &b)
    {
        string al = a, bl = b;
        transform(al.begin(), al.end(), al.begin(), ::tolower);
        transform(bl.begin(), bl.end(), bl.begin(), ::tolower);
        if (al != bl)
            return al < bl;
        return a < b;
    }

public:
    void add_user(string &uname)
    {
        string name_l = to_lower(uname);
        if (users_encrypt.find(name_l) == users_encrypt.end())
        {
            int new_id = users_decrypt.size();
            users_encrypt[name_l] = new_id;
            users_decrypt.push_back(uname);
            graph.add_user();
            user_posts.emplace_back();
            cout << "User " << uname << " added." << endl;
        }
        else
        {
            cout << "Error: Username already exists." << endl;
        }
    }

    void add_friend(string &u1, string &u2)
    {
        string u1_l = to_lower(u1);
        string u2_l = to_lower(u2);

        if (users_encrypt.count(u1_l) && users_encrypt.count(u2_l))
        {
            int id1 = users_encrypt[u1_l];
            int id2 = users_encrypt[u2_l];
            graph.add_friend(id1, id2);
            cout << "Friendship between " << u1 << " and " << u2 << " added." << endl;
        }
        else
        {
            cout << "Error: One or both users not found." << endl;
        }
    }

    void list_friends(string &uname)
    {
        string name_l = to_lower(uname);
        if (users_encrypt.count(name_l))
        {
            int id = users_encrypt[name_l];
            vector<int> friend_ids = graph.get_friends(id);
            vector<string> friend_list;
            for (int id : friend_ids)
            {
                friend_list.push_back(users_decrypt[id]);
            }
            sort(friend_list.begin(), friend_list.end(), c_sort);
            for (string name : friend_list)
            {
                cout << name << endl;
            }
        }
        else
        {
            cout << "Error: User not found." << endl;
        }
    }

    void degrees_of_separation(string &u1, string &u2)
    {
        string u1_l = to_lower(u1);
        string u2_l = to_lower(u2);
        if (users_encrypt.count(u1_l) && users_encrypt.count(u2_l))
        {
            int id1 = users_encrypt[u1_l];
            int id2 = users_encrypt[u2_l];
            int dist = graph.degrees_of_separation(id1, id2);
            cout << "Degrees of separation: " << dist << endl;
        }
        else
        {
            cout << "Error: One or both users not found." << endl;
        }
    }

    void suggest_friends(string &uname, int num)
    {
        if (num <= 0)
            return;
        string name_l = to_lower(uname);
        if (!users_encrypt.count(name_l))
        {
            cout << "Error: User not found." << endl;
            return;
        }

        int uid = users_encrypt[name_l];
        unordered_set<int> my_friends;
        for (int id : graph.get_friends(uid))
        {
            my_friends.insert(id);
        }

        unordered_map<int, int> mutuals;
        for (int fid : graph.get_friends(uid))
        {
            for (int ffid : graph.get_friends(fid))
            {
                if (ffid != uid && my_friends.find(ffid) == my_friends.end())
                {
                    mutuals[ffid]++;
                }
            }
        }

        vector<pair<int, int>> v;
        for (auto &pair : mutuals)
        {
            v.push_back({pair.second, pair.first});
        }
        sort(v.begin(), v.end(), [&](pair<int, int> &a, pair<int, int> &b)
             {
            if (a.first != b.first) return a.first > b.first;
            return c_sort(users_decrypt[a.second], users_decrypt[b.second]); });

        for (int i = 0; i < min(num, (int)v.size()); i++)
        {
            if (v[i].first == 1)
                cout << users_decrypt[v[i].second] << " (" << v[i].first << " mutual friend)" << endl;
            else
                cout << users_decrypt[v[i].second] << " (" << v[i].first << " mutual friends)" << endl;
        }
        if (v.size() == 0)
            cout << "No suggestions found!" << endl;
    }

    void add_post(string &uname, string &content)
    {
        string name_l = to_lower(uname);
        if (users_encrypt.count(name_l))
        {
            int id = users_encrypt[name_l];
            Post p = {content, timer++};
            user_posts[id].add_post(p);
            cout << "Post added by " << uname << "." << endl;
        }
        else
        {
            cout << "Error: User not found." << endl;
        }
    }

    void output_posts(string &uname, int num)
    {
        string name_l = to_lower(uname);
        if (users_encrypt.count(name_l))
        {
            int id = users_encrypt[name_l];
            vector<Post> posts = user_posts[id].get_recent_posts(num);
            for (auto &p : posts)
            {
                cout << p.content << endl;
            }
        }
        else
        {
            cout << "Error: User not found." << endl;
        }
    }
};

int main()
{
    SocialNet net;
    string line;

    while (getline(cin, line))
    {
        stringstream ss(line);
        string cmd;
        ss >> cmd;

        if (cmd == "ADD_USER")
        {
            string uname;
            ss >> uname;
            net.add_user(uname);
        }
        else if (cmd == "ADD_FRIEND")
        {
            string u1, u2;
            ss >> u1 >> u2;
            net.add_friend(u1, u2);
        }
        else if (cmd == "LIST_FRIENDS")
        {
            string uname;
            ss >> uname;
            net.list_friends(uname);
        }
        else if (cmd == "DEGREES_OF_SEPARATION")
        {
            string u1, u2;
            ss >> u1 >> u2;
            net.degrees_of_separation(u1, u2);
        }
        else if (cmd == "SUGGEST_FRIENDS")
        {
            string uname;
            int n;
            ss >> uname >> n;
            net.suggest_friends(uname, n);
        }
        else if (cmd == "ADD_POST")
        {
            string uname;
            ss >> uname;
            string content;
            getline(ss, content);
            size_t first_char = content.find_first_not_of(" \t");

            if (first_char == string::npos)
            {
                content = "";
            }
            else
            {
                content = content.substr(first_char);
            }
            if (content.size() >= 2 && content.front() == '"' && content.back() == '"')
            {
                content = content.substr(1, content.size() - 2);
            }
            net.add_post(uname, content);
        }
        else if (cmd == "OUTPUT_POSTS")
        {
            string uname;
            int n;
            ss >> uname >> n;
            net.output_posts(uname, n);
        }
        else if (cmd == "EXIT")
            break;
        else if (!cmd.empty())
        {
            cout << "Error: Unknown command." << endl;
        }
    }
    return 0;
}