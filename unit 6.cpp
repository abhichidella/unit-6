#include <iostream>
#include <queue>
#include <map>
#include <vector>
#include <string>
using namespace std;

// Tree node structure
struct HuffNode {
    char symbol;
    int count;
    HuffNode *leftChild, *rightChild;

    HuffNode(char s, int c) {
        symbol = s;
        count = c;
        leftChild = rightChild = nullptr;
    }
};

// Comparator for priority queue (min-heap)
struct MinCompare {
    bool operator()(HuffNode* n1, HuffNode* n2) {
        return n1->count > n2->count;
    }
};

// Function for preorder traversal
void printPreorder(HuffNode* node, string code) {
    if (node == nullptr) return;

    // print only if it is a leaf node
    if (node->symbol != '$') {
        cout << node->symbol << " : " << code << endl;
    }

    printPreorder(node->leftChild, code + "0");
    printPreorder(node->rightChild, code + "1");
}

// Build Huffman Tree
HuffNode* buildHuffman(string letters, vector<int> freq) {
    priority_queue<HuffNode*, vector<HuffNode*>, MinCompare> pq;

    for (int i = 0; i < letters.size(); i++) {
        pq.push(new HuffNode(letters[i], freq[i]));
    }

    while (pq.size() > 1) {
        HuffNode* n1 = pq.top(); pq.pop();
        HuffNode* n2 = pq.top(); pq.pop();

        HuffNode* combined = new HuffNode('$', n1->count + n2->count);
        combined->leftChild = n1;
        combined->rightChild = n2;

        pq.push(combined);
    }

    return pq.top(); // root
}

int main() {
    // Example 1
    string S1 = "abcdef";
    vector<int> freq1 = {5, 9, 12, 13, 16, 45};
    cout << "Example 1:\n";
    HuffNode* root1 = buildHuffman(S1, freq1);
    printPreorder(root1, "");
    cout << endl;

    // Example 2
    string S2 = "xyz";
    vector<int> freq2 = {10, 20, 30};
    cout << "Example 2:\n";
    HuffNode* root2 = buildHuffman(S2, freq2);
    printPreorder(root2, "");
    cout << endl;

    // Example 3
    string S3 = "pqrs";
    vector<int> freq3 = {7, 14, 28, 35};
    cout << "Example 3:\n";
    HuffNode* root3 = buildHuffman(S3, freq3);
    printPreorder(root3, "");
    cout << endl;

    return 0;
}
