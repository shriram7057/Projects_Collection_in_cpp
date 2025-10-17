/*
README:
# File Compression Tool (Huffman Encoding Demo)
A simplified text compression tool using frequency-based encoding.
## Features
- Counts character frequencies.
- Demonstrates basic compression logic.
*/

#include <iostream>
#include <map>
#include <queue>
#include <vector>
using namespace std;

struct Node
{
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f) : ch(c), freq(f), left(NULL), right(NULL) {}
};

struct cmp
{
    bool operator()(Node *a, Node *b) { return a->freq > b->freq; }
};

void printCodes(Node *root, string str)
{
    if (!root)
        return;
    if (root->ch != '#')
        cout << root->ch << ": " << str << endl;
    printCodes(root->left, str + "0");
    printCodes(root->right, str + "1");
}

int main()
{
    string text;
    cout << "Enter text to compress: ";
    getline(cin, text);

    map<char, int> freq;
    for (char c : text)
        freq[c]++;

    priority_queue<Node *, vector<Node *>, cmp> pq;
    for (auto p : freq)
        pq.push(new Node(p.first, p.second));

    while (pq.size() > 1)
    {
        Node *l = pq.top();
        pq.pop();
        Node *r = pq.top();
        pq.pop();
        Node *node = new Node('#', l->freq + r->freq);
        node->left = l;
        node->right = r;
        pq.push(node);
    }

    cout << "\nGenerated Huffman Codes:\n";
    printCodes(pq.top(), "");
}
