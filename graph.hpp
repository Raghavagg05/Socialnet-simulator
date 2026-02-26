#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

class Graph
{
private:
    vector<vector<int>> adj;
    int user_count;

public:
    Graph()
    {
        user_count = 0;
    }

    void add_user()
    {
        adj.push_back({});
        user_count++;
    }

    void add_friend(int user1, int user2)
    {
        if (user1 < user_count && user2 < user_count)
        {
            adj[user1].push_back(user2);
            adj[user2].push_back(user1);
        }
    }

    vector<int> &get_friends(int user)
    {
        return adj[user];
    }

    int degrees_of_separation(int start_user, int end_user)
    {
        if (start_user == end_user)
        {
            return 0;
        }

        queue<int> q;
        q.push(start_user);

        vector<int> distance(user_count, -1);
        distance[start_user] = 0;

        while (!q.empty())
        {
            int currentUser = q.front();
            q.pop();

            for (int neighbor : adj[currentUser])
            {
                if (distance[neighbor] == -1)
                {
                    distance[neighbor] = distance[currentUser] + 1;

                    q.push(neighbor);

                    if (neighbor == end_user)
                    {
                        return distance[neighbor];
                    }
                }
            }
        }

        return -1;
    }

    int get_user_count()
    {
        return user_count;
    }
};

#endif // GRAPH_HPP