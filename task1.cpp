#include <iostream>
using namespace std;

class Node {
public:
    int data;
    int height;
    Node* l;
    Node* r;

    Node(int val) {
        data = val;
        height = 1;
        l = r = NULL;
    }
};

class AVL {
public:
    Node* root;

    AVL() {
        root = NULL;
    }

    int givemehieght(Node* n) {
        if (n == NULL) {
            return 0;
        }
        return n->height;
    }

    int balance(Node* n) {
        if (n == NULL) {
            return 0;
        }
        return givemehieght(n->l) - givemehieght(n->r);
    }

    Node* rightrotation(Node* y) {
        Node* x = y->l;
        Node* T2 = x->r;

        x->r = y;
        y->l = T2;

        y->height = 1 + max(givemehieght(y->l), givemehieght(y->r));
        x->height = 1 + max(givemehieght(x->l), givemehieght(x->r));

        return x;
    }

    Node* leftrotate(Node* x) {
        Node* y = x->r;
        Node* T2 = y->l;

        y->l = x;
        x->r = T2;

        x->height = 1 + max(givemehieght(x->l), givemehieght(x->r));
        y->height = 1 + max(givemehieght(y->l), givemehieght(y->r));

        return y;
    }

    Node* insertit(Node* node, int val) {
        if (node == NULL) {
            return new Node(val);
        }

        if (val > node->data) {
            node->r = insertit(node->r, val);
        } else if (val < node->data) {
            node->l = insertit(node->l, val);
        } else {
            return node; // duplicate values skip
        }

        // Height update
        node->height = 1 + max(givemehieght(node->l), givemehieght(node->r));

        // Balancing the tree if needed
        int balancee = balance(node);

        // LL
        if (balancee > 1 && val < node->l->data) {
            return rightrotation(node);
        }
        // LR
        else if (balancee > 1 && val > node->l->data) {
            node->l = leftrotate(node->l);
            return rightrotation(node);
        }
        // RR
        else if (balancee < -1 && val > node->r->data) {
            return leftrotate(node);
        }
        // RL
        else if (balancee < -1 && val < node->r->data) {
            node->r = rightrotation(node->r);
            return leftrotate(node);
        }

        return node;
    }

    void insertWithPrint(int val) {
        root = insertit(root, val);
        cout << "After inserting " << val << " (rebalanced tree): ";
        printTree(root);
        cout << endl;
    }

    Node* minValueNode(Node* node) {
        Node* curr = node;
        while (curr != NULL && curr->l != NULL) {
            curr = curr->l;
        }
        return curr;
    }

    Node* deleteNode(Node* node, int val) {
        if (node == NULL) {
            return node;
        }

        if (val < node->data) {
            node->l = deleteNode(node->l, val);
        } else if (val > node->data) {
            node->r = deleteNode(node->r, val);
        } else {
            // 0 or 1 child
            if (node->l == NULL || node->r == NULL) {
                Node* temp = node->l ? node->l : node->r;
                if (temp == NULL) {
                    temp = node;
                    node = NULL;
                } else {
                    *node = *temp;
                }
                delete temp;
            } else {
                // 2 children: inorder successor
                Node* temp = minValueNode(node->r);
                node->data = temp->data;
                node->r = deleteNode(node->r, temp->data);
            }
        }

        if (node == NULL) {
            return node;
        }

        // Height update
        node->height = 1 + max(givemehieght(node->l), givemehieght(node->r));

        int balancee = balance(node);

        // LL
        if (balancee > 1 && balance(node->l) >= 0) {
            return rightrotation(node);
        }
        // LR
        if (balancee > 1 && balance(node->l) < 0) {
            node->l = leftrotate(node->l);
            return rightrotation(node);
        }
        // RR
        if (balancee < -1 && balance(node->r) <= 0) {
            return leftrotate(node);
        }
        // RL
        if (balancee < -1 && balance(node->r) > 0) {
            node->r = rightrotation(node->r);
            return leftrotate(node);
        }

        return node;
    }

    void deleteWithPrint(int val) {
        root = deleteNode(root, val);
        cout << "After deleting " << val << " (rebalanced tree): ";
        printTree(root);
        cout << endl;
    }
    void collectDescending(Node* node, int arr[], int& idx, int maxCount) {
        if (node == NULL || idx >= maxCount) {
            return;
        }
        collectDescending(node->r, arr, idx, maxCount);
        if (idx < maxCount) {
            arr[idx++] = node->data;
        }
        collectDescending(node->l, arr, idx, maxCount);
    }

    // Normal inorder (left -> root -> right) gives ascending order (smallest first)
    void collectAscending(Node* node, int arr[], int& idx, int maxCount) {
        if (node == NULL || idx >= maxCount) {
            return;
        }
        collectAscending(node->l, arr, idx, maxCount);
        if (idx < maxCount) {
            arr[idx++] = node->data;
        }
        collectAscending(node->r, arr, idx, maxCount);
    }

    void queryTopK(int k, string criteria) {
        if (root == NULL || k <= 0) {
            cout << "Tree is empty or invalid k." << endl;
            return;
        }

        int topArr[100];
        int count = 0;

        if (criteria == "min" || criteria == "minimum") {
            collectAscending(root, topArr, count, k);
            cout << "Top " << count << " (minimum): ";
        } else {
            // Default / "max" / "maximum" / "sum"
            collectDescending(root, topArr, count, k);
            cout << "Top " << count << " (maximum): ";
        }

        int sum = 0;
        for (int i = 0; i < count; i++) {
            cout << topArr[i] << " ";
            sum += topArr[i];
        }
        cout << endl;

        if (criteria == "sum") {
            cout << "Sum of top " << count << " elements: " << sum << endl;
        }
    }

    void deleteTopK(int k, string criteria) {
        if (root == NULL || k <= 0) {
            cout << "Nothing to delete." << endl;
            return;
        }

        int targetArr[100];
        int count = 0;

        if (criteria == "min" || criteria == "minimum") {
            collectAscending(root, targetArr, count, k);
        } else {
            collectDescending(root, targetArr, count, k);
        }

        for (int i = 0; i < count; i++) {
            deleteWithPrint(targetArr[i]);
        }
    }

    // Preorder print with balance factor for quick verification
    void printTree(Node* node) {
        if (node == NULL) {
            return;
        }
        cout << node->data << "(bf=" << balance(node) << ") ";
        printTree(node->l);
        printTree(node->r);
    }
};

int main() {
    AVL tree;
    int vals[] = {40, 20, 60, 10, 30, 50, 70, 5};
    int n = sizeof(vals) / sizeof(vals[0]);

    for (int i = 0; i < n; i++) {
        tree.insertWithPrint(vals[i]);
    }

    cout << endl;

    // 2. Query top k elements based on user criteria ("max", "min", "sum")
    int k = 3;
    tree.queryTopK(k, "max");
    tree.queryTopK(k, "min");
    tree.queryTopK(k, "sum");

    cout << endl;

    tree.deleteTopK(2, "max");

    return 0;
}