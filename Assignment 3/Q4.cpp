
#include<iostream>
#include<queue>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int d) {
        data = d;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

class AVL {
public:
   
    int getHeight(Node* root) {
        if(root == NULL) return 0;

        return root->height;
    }

    int getBalance(Node* root) {
        if(root == NULL) return 0;

        return getHeight(root->left) - getHeight(root->right);
    }

    void updateHeight(Node* root) {
        if(root == NULL)
            return;

        int lh = getHeight(root->left);
        int rh = getHeight(root->right);

        if(lh > rh) root->height = lh + 1;
        else root->height = rh + 1;
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node* insert(Node* root, int key) {

        if(root == NULL)
            return new Node(key);

        if(key < root->data)
            root->left = insert(root->left, key);

        else if(key > root->data)
            root->right = insert(root->right, key);

        else
            return root;

        updateHeight(root);

        int bf = getBalance(root);

        if(bf > 1 && key < root->left->data)
            return rightRotate(root);

        if(bf < -1 && key > root->right->data)
            return leftRotate(root);

        if(bf > 1 && key > root->left->data) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if(bf < -1 && key < root->right->data) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    Node* findMin(Node* root) {
        Node* temp = root;

        while(temp->left != NULL)
            temp = temp->left;

        return temp;
    }

    Node* deleteNode(Node* root, int key) {

        if(root == NULL)
            return root;

        if(key < root->data)
            root->left = deleteNode(root->left, key);

        else if(key > root->data)
            root->right = deleteNode(root->right, key);

        else {

            if(root->left == NULL && root->right == NULL) {
                delete root;
                return NULL;
            }

            else if(root->left == NULL) {
                Node* temp = root->right;
                delete root;
                return temp;
            }

            else if(root->right == NULL) {
                Node* temp = root->left;
                delete root;
                return temp;
            }

            else {
                Node* temp = findMin(root->right);
                root->data = temp->data;
                root->right = deleteNode(root->right, temp->data);
            }
        }
        updateHeight(root);

        int bf = getBalance(root);

        if(bf > 1 && getBalance(root->left) >= 0) {
            return rightRotate(root);
        }

        if(bf > 1 && getBalance(root->left) < 0) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if(bf < -1 && getBalance(root->right) <= 0) {
            return leftRotate(root);
        }

        if(bf < -1 && getBalance(root->right) > 0) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    void inorder(Node* root) {
        if(root == NULL) return;

        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }

    void preorder(Node* root) {
        if(root == NULL) return;

        cout << root->data << " ";
        preorder(root->left);
        preorder(root->right);
    }

    void postorder(Node* root) {
        if(root == NULL) return;

        postorder(root->left);
        postorder(root->right);
        cout << root->data << " ";
    }

    void levelorder(Node* root) {
        if(root == NULL) return;

        queue<Node*> q;

        q.push(root);

        while(!q.empty()) {
            Node* temp = q.front();
            q.pop();
            cout << temp->data << " ";

            if(temp->left != NULL) q.push(temp->left);
            if(temp->right != NULL) q.push(temp->right);
        }
    }

    void display(Node* root) {
        if(root == NULL)
            return;

        queue<Node*> q;
        q.push(root);

        while(!q.empty()) {

            int size = q.size();

            for(int i = 0; i < size; i++) {

                Node* temp = q.front();
                q.pop();

                cout << temp->data
                    << "(" << getBalance(temp) << ") ";

                if(temp->left != NULL)
                    q.push(temp->left);

                if(temp->right != NULL)
                    q.push(temp->right);
            }

            cout << endl;
        }
    }
};

int main() {
    AVL tree;
    Node* root = NULL;

    int arr[] = {
        45, 25, 65, 15, 35, 55, 75,
        10, 20, 30, 40, 50, 60, 80,
        5, 8, 7, 27, 26
    };

    int n = size(arr);
    cout << "INITIAL INSERTIONS\n";

    for(int i = 0; i < n; i++) {
        root = tree.insert(root, arr[i]);

        cout << "\nAfter inserting " << arr[i] << ":\n";

        tree.display(root);
        cout << "\n";
    }

    cout << "\nSPECIAL INSERTION: 6\n";
    root = tree.insert(root, 6);

    tree.display(root);
    cout << "\n";

    int del[] = {80, 75, 65, 55, 45, 35};

    int m = size(del);

    cout << "\nDELETION PHASE\n";

    for(int i = 0; i < m; i++) {
        root = tree.deleteNode(root, del[i]);

        cout << "\nAfter deleting " << del[i] << ":\n";

        tree.display(root);
        cout << "\n";
    }

    cout << "\nFINAL AVL TREE\n";
    tree.display(root);

    cout << "\n\nINORDER: ";
    tree.inorder(root);

    cout << "\n\nPREORDER: ";
    tree.preorder(root);

    cout << "\n\nPOSTORDER: ";
    tree.postorder(root);

    cout << "\n\nLEVELORDER: ";
    tree.levelorder(root);

    cout << endl;

    return 0;
}
