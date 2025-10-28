#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int MAX_LEAF_SIZE = 8;

struct Node {
    int weight;
    int height;
    string text;
    Node* left;
    Node* right;

    Node(const string& s) 
        : weight(s.size()), height(1), text(s),
          left(nullptr), right(nullptr) {}
    Node()
        : weight(0), height(1), text(""), left(nullptr),
          right(nullptr) {}

    bool isLeaf() const {
        return left == nullptr && right == nullptr;
    }
};

class Rope {
    Node* root;

    int getHeight(Node* node) {
        return node ? node->height : 0;
    }

    int getBalance(Node* node) {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    void updateHeight(Node* node) {
        if (!node) return;
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    }

    void updateWeight(Node* node) {
        if (node && !node->isLeaf()) {
            node->weight = getLength(node->left);
        }
    }

    int getLength(Node* node) const {
        if (!node) return 0;
        if (node->isLeaf()) return node->text.size();
        return node->weight + getLength(node->right);
    }

    Node* copyNode(Node* node) {
        if (!node) return nullptr;

        Node* newNode = new Node();
        newNode->weight = node->weight;
        newNode->height = node->height;
        newNode->text = node->text;
        newNode->left = copyNode(node->left);
        newNode->right = copyNode(node->right);

        return newNode;
    }

    void deleteNode(Node* node) {
        if (!node) return;
        deleteNode(node->left);
        deleteNode(node->right);
        delete node;
    }

    Node* rightRotate(Node* P) {
        if (!P || !P->left) return P;
        
        Node* Q = P->left;

        Node* newP = copyNode(P);
        Node* newQ = copyNode(Q);

        newP->left = newQ->right;
        newQ->right = newP;

        updateHeight(newP);
        updateWeight(newP);
        updateHeight(newQ);
        updateWeight(newQ);

        return newQ;
    }

    Node* leftRotate(Node* P) {
        if (!P || !P->right) return P;

        Node* Q = P->right;

        Node* newP = copyNode(P);
        Node* newQ = copyNode(Q);

        newP->right = newQ->left;
        newQ->left = newP;

        updateHeight(newP);
        updateWeight(newP);
        updateHeight(newQ);
        updateWeight(newQ);

        return newQ;
    }

    Node* balance(Node* node) {
        if (!node) return node;

        updateHeight(node);
        updateWeight(node);

        int bf = getBalance(node);

        if (bf > 1) {
            if (getBalance(node->left) < 0) {
                node->left = leftRotate(node->left);
            }
            return rightRotate(node);
        }

        if (bf < -1) {
            if (getBalance(node->right) > 0) {
                node->right = rightRotate(node->right);
            }
            return leftRotate(node);
        }

        return node;
    }

    Node* buildFromString(const string& s, int start, int end) {
        if (start >= end) return nullptr;

        if (end - start <= MAX_LEAF_SIZE) {
            return new Node(s.substr(start, end - start));
        }

        int mid = (start + end) / 2;
        Node* node = new Node();
        node->left = buildFromString(s, start, mid);
        node->right = buildFromString(s, mid, end);
        node->weight = getLength(node->left);
        updateHeight(node);

        return balance(node);
    }

    string getString(Node* node) const {
        if (!node) return "";
        if (node->isLeaf()) return node->text;
        return getString(node->left) + getString(node->right);
    }

    char charAt(Node* node, int index) const {
        if (!node || index < 0) return '\0';
        if (node->isLeaf()) {
            return node->text[index];
        }
        
        int totalLength = getLength(node);
        if (index >= totalLength) return '\0';
        if (index < node->weight) {
            return charAt(node->left, index);
        }
        return charAt(node->right, index - node->weight);
    }

    pair<Node*, Node*> splitNode(Node* node, int index) {
        if (!node) return {nullptr, nullptr};

        if (node->isLeaf()) {
            if (index <= 0) return {nullptr, copyNode(node)};
            if ((size_t)index >= node->text.size()) return {copyNode(node), nullptr};

            Node* left = new Node(node->text.substr(0, index));
            Node* right = new Node(node->text.substr(index));
            return {left, right};
        }

        if (index <= node->weight) {
            auto [l1, l2] = splitNode(node->left, index);
            Node* right = concat(l2, copyNode(node->right));
            return {l1, right};
        } else {
            auto [r1, r2] = splitNode(node->right, index - node->weight);
            Node* left = concat(copyNode(node->left), r1);
            return {left, r2};
        }
    }

    Node* concat(Node* left, Node* right) {
        if (!left) return right; 
        if (!right) return left;

        Node* node = new Node();
        node->left = left;
        node->right = right;
        node->weight = getLength(left);
        updateHeight(node);

        return balance(node);
    }

    void printLeaves(Node* node, vector<string>& leaves) const {
        if (!node) return;
        if (node->isLeaf()) {
            leaves.push_back(node->text);
            return;
        }
        printLeaves(node->left, leaves);
        printLeaves(node->right, leaves);
    }
    
    void printNodes(Node* node, vector<int>& weights) const {
        if (!node || node->isLeaf()) return;
        weights.push_back(node->weight);
        printNodes(node->left, weights);
        printNodes(node->right, weights);
    }

public:
    Rope(const string& s) {
        root = buildFromString(s, 0, s.size());
    }

    Rope(Node* node) : root(node) {}

    Rope(const Rope& other) : root(copyNode(other.root)) {}

    ~Rope() {
        deleteNode(root);
    }

    string toString() {
        return getString(root);
    }

    void print() const {
        vector<string> leaves;
        printLeaves(root, leaves);

        int leafCounter = 0;
        for (auto& leaf : leaves) {
            cout << "Leaf " << ++leafCounter << ": " << leaf << endl;
        }

        vector<int> weights;
        printNodes(root, weights);

        int nodeCounter = 0;
        for (int w: weights) {
            cout << "Node " << ++nodeCounter << ": " << w << endl;
        }

        cout << getString(root) << endl;
    }

    char index(int i) const {
        if (i < 0 || i >= getLength(root)) {
            return '\0';
        }
        return charAt(root, i);
    }

    Rope insert(int index, const string& s) {
        int len = getLength(root);
        if (index < 0) index = 0;
        if (index > len) index = len;
        auto [l, r] = splitNode(root, index);
        Node* mid = buildFromString(s, 0, s.size());
        Node* newRoot = concat(concat(l, mid), r);
        return Rope(newRoot);
    }

    Rope deleteSubstring(int index, int length) {
        auto [l, tmp] = splitNode(root, index);
        auto [mid, r] = splitNode(tmp, length);
        deleteNode(mid);
        Node* newRoot = concat(l, r);
        return Rope(newRoot);
    }

    pair<Rope, Rope> split(int index) {
        auto [l, r] = splitNode(root, index);
        return {Rope(l), Rope(r)};
    }
};

