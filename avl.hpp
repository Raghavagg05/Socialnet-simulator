#ifndef AVLTREE_HPP
#define AVLTREE_HPP

#include <string>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Post
{
    string content;
    long long timestamp;
};

class AVLTree
{
private:
    struct Node
    {
        Post data;
        Node *left;
        Node *right;
        int height;

        Node(Post post_data)
        {
            data = post_data;
            left = right = NULL;
            height = 0;
        }
    };

    Node *root;

    int get_height(Node *node)
    {
        if (node == NULL)
            return -1;
        return node->height;
    }

    void upd_height(Node *node)
    {
        if (node != NULL)
        {
            node->height = 1 + max(get_height(node->left), get_height(node->right));
        }
    }

    int get_bf(Node *node)
    {
        if (node == NULL)
            return 0;
        return get_height(node->left) - get_height(node->right);
    }

    Node *rightRotate(Node *y)
    {
        Node *x = y->left;
        Node *T2 = x->right;

        x->right = y;
        y->left = T2;

        upd_height(y);
        upd_height(x);

        return x;
    }

    Node *leftRotate(Node *y)
    {
        Node *x = y->right;
        Node *T2 = x->left;

        x->left = y;
        y->right = T2;

        upd_height(y);
        upd_height(x);

        return x;
    }

    Node *insert(Node *node, Post post_data)
    {
        if (node == NULL)
        {
            return new Node(post_data);
        }
        if (post_data.timestamp < node->data.timestamp)
        {
            node->left = insert(node->left, post_data);
        }
        else
        {
            node->right = insert(node->right, post_data);
        }

        upd_height(node);

        int balance = get_bf(node);

        if (balance > 1 && post_data.timestamp < node->left->data.timestamp)
        {
            return rightRotate(node);
        }
        if (balance < -1 && post_data.timestamp > node->right->data.timestamp)
        {
            return leftRotate(node);
        }
        if (balance > 1 && post_data.timestamp > node->left->data.timestamp)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && post_data.timestamp < node->right->data.timestamp)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void reverse_inorder(Node *node, int &count, vector<Post> &posts)
    {
        if (node == NULL || count == 0)
        {
            return;
        }
        reverse_inorder(node->right, count, posts);

        if (count > 0)
        {
            posts.push_back(node->data);
            count--;
        }

        reverse_inorder(node->left, count, posts);
    }

public:
    AVLTree()
    {
        root = NULL;
    }

    void add_post(Post post_data)
    {
        root = insert(root, post_data);
    }

    vector<Post> get_recent_posts(int num)
    {
        vector<Post> posts;
        int count = num;

        if (num == -1)
        {
            count = INT_MAX;
        }

        reverse_inorder(root, count, posts);
        return posts;
    }
};

#endif // AVLTREE_HPP