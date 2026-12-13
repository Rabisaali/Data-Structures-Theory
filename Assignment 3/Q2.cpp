#include<iostream>
#include<string>
#include<queue>
#include<iomanip>
using namespace std;

class Laptop {
public:
    string model;
    int highestSellingPrice;
    int lowestPurchasePrice;

    Laptop() {
        model = "";
        highestSellingPrice = 0;
        lowestPurchasePrice = 0;
    }

    Laptop(string m, int selling, int purchase) {
        model = m;
        highestSellingPrice = selling;
        lowestPurchasePrice = purchase;
    }
};

class Node {
public:
    Laptop data;
    Node* left;
    Node* right;
    int height;

    Node(Laptop l) {
        data = l;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

class AVL {
public:

    Node* root;

    AVL() {
        root = NULL;
    }

    bool lessKey(Laptop a, Laptop b) {

        if(a.highestSellingPrice < b.highestSellingPrice) return true;
        if(a.highestSellingPrice > b.highestSellingPrice) return false;

        return a.model < b.model;
    }

    bool sameKey(Laptop a, Laptop b) {
        return a.highestSellingPrice == b.highestSellingPrice && a.model == b.model;
    }

    int getHeight(Node* node) {
        if(node == NULL) return 0;

        return node->height;
    }

    int getBalance(Node* node) {
        if(node == NULL) return 0;

        return getHeight(node->left) - getHeight(node->right);
    }

    void updateHeight(Node* node) {
        if(node == NULL) return;

        int lh = getHeight(node->left);
        int rh = getHeight(node->right);

        if(lh > rh) node->height = lh + 1;
        else node->height = rh + 1;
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

    Node* searchExact(Node* node, Laptop key) {

        if(node == NULL) return NULL;

        if(sameKey(node->data, key)) return node;
        if(lessKey(key, node->data)) return searchExact(node->left, key);

        return searchExact(node->right, key);
    }

    Node* insertNode(Node* node, Laptop key) {

        if(node == NULL) return new Node(key);

        if(lessKey(key, node->data)) node->left = insertNode(node->left, key);

        else node->right = insertNode(node->right, key);

        updateHeight(node);

        int bf = getBalance(node);

        if(bf > 1 && lessKey(key, node->left->data)) {
            cout << "LL Rotation at " << node->data.highestSellingPrice << " | BF(node) = " << bf << ", BF(left child) = " << getBalance(node->left) << endl;
            return rightRotate(node);
        }

        if(bf < -1 && lessKey(node->right->data, key)) {

            cout << "RR Rotation at " << node->data.highestSellingPrice << " | BF(node) = " << bf << ", BF(right child) = " << getBalance(node->right) << endl;
            return leftRotate(node);
        }

        if(bf > 1 && lessKey(node->left->data, key)) {

            cout << "LR Rotation at " << node->data.highestSellingPrice << " | BF(node) = " << bf << ", BF(left child) = " << getBalance(node->left) << endl;
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if(bf < -1 && lessKey(key, node->right->data)) {

            cout << "RL Rotation at " << node->data.highestSellingPrice << " | BF(node) = " << bf << ", BF(right child) = " << getBalance(node->right) << endl;
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void insert(Laptop key) {
        cout << "\nInserting: " << key.model << endl;

        if(key.lowestPurchasePrice > key.highestSellingPrice) {

            cout << "Rejected: Purchase price is greater than selling price.\n";
            return;
        }

        if(searchExact(root, key) != NULL) {
            cout << "Rejected: Same model and selling price already exist.\n";
            return;
        }

        root = insertNode(root, key);
        cout << "Insertion successful.\n";
    }

    Node* findMin(Node* node) {

        Node* temp = node;
        while(temp->left != NULL) temp = temp->left;

        return temp;
    }

    Node* deleteNode(Node* node, Laptop key) {

        if(node == NULL)
            return NULL;

        if(lessKey(key, node->data)) node->left = deleteNode(node->left, key);

        else if(lessKey(node->data, key)) node->right = deleteNode(node->right, key);

        else {

            if(node->left == NULL && node->right == NULL) {
                delete node;
                return NULL;
            }

            else if(node->left == NULL) {

                Node* temp = node->right;
                delete node;
                return temp;
            }

            else if(node->right == NULL) {

                Node* temp = node->left;
                delete node;
                return temp;
            }

            else {
                Node* temp = findMin(node->right);
                node->data = temp->data;
                node->right = deleteNode(node->right, temp->data);
            }
        }

        updateHeight(node);
        int bf = getBalance(node);

        if(bf > 1 && getBalance(node->left) >= 0) {
            cout << "Deletion: LL Rotation at " << node->data.highestSellingPrice << endl;
            return rightRotate(node);
        }

        if(bf > 1 && getBalance(node->left) < 0) {

            cout << "Deletion: LR Rotation at " << node->data.highestSellingPrice << endl;
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if(bf < -1 && getBalance(node->right) <= 0) {

            cout << "Deletion: RR Rotation at " << node->data.highestSellingPrice << endl;
            return leftRotate(node);
        }

        if(bf < -1 && getBalance(node->right) > 0) {

            cout << "Deletion: RL Rotation at " << node->data.highestSellingPrice << endl;
            node->right = rightRotate(node->right);

            return leftRotate(node);
        }

        return node;
    }

    Node* findByPrice(Node* node, int price) {

        if(node == NULL) return NULL;

        if(node->data.highestSellingPrice == price) return node;

        if(price < node->data.highestSellingPrice) return findByPrice(node->left, price);

        return findByPrice(node->right, price);
    }

    void deleteByPrice(int price) {

        cout << "\nDeleting selling price: " << price << endl;
        int count = 0;

        while(true) {

            Node* temp = findByPrice(root, price);

            if(temp == NULL) break;

            Laptop key = temp->data;

            cout << "\nBefore removing: " << key.model << endl;

            display();

            root = deleteNode(root, key);
            count++;

            cout << "\nAfter removing: " << key.model << endl;

            display();
        }

        if(count == 0) {
            cout << "Not found.\n";
        }
        else {
            cout << "\nTotal records deleted: " << count << endl;
        }
    }

    void rangeSearch(Node* node, int low, int high) {

        if(node == NULL) return;

        int price = node->data.highestSellingPrice;

        if(price >= low) rangeSearch(node->left, low, high);

        if(price >= low && price <= high) {
            cout << left << setw(22) << node->data.model << setw(15) << node->data.highestSellingPrice << setw(15) << node->data.lowestPurchasePrice << endl;
        }

        if(price <= high) rangeSearch(node->right, low, high);
    }

    void searchRange(int low, int high) {

        if(low > high) {
            cout << "Bounds reversed. Swapping them.\n";

            int temp = low;
            low = high;
            high = temp;
        }

        cout << "\nRange: " << low << " to " << high << endl;

        cout << left << setw(22) << "Model" << setw(15) << "Selling Price" << setw(15) << "Purchase Price" << endl;

        rangeSearch(root, low, high);
    }

    void inorderDisplay(Node* node, int& count) {

        if(node == NULL) return;

        inorderDisplay(node->left, count);

        cout << left << setw(22) << node->data.model << setw(15) << node->data.highestSellingPrice << setw(15) << node->data.lowestPurchasePrice << setw(10) << node->height << setw(10) << getBalance(node) << endl;
        count++;

        inorderDisplay(node->right, count);
    }

    int countNodes(Node* node) {

        if(node == NULL) return 0;

        return 1 + countNodes(node->left) + countNodes(node->right);
    }

    void display() {
        cout << "\nLAPTOP RECORDS \n";

        cout << left << setw(22) << "Model" << setw(15) << "Selling Price" << setw(15) << "Purchase Price" << setw(10) << "Height" << setw(10) << "BF" << endl;

        int count = 0;

        inorderDisplay(root, count);

        cout << "\nTotal Records: " << countNodes(root);
        cout << "\nOverall Tree Height: " << getHeight(root) << endl;
    }

    void displayTree() {

        if(root == NULL) {
            cout << "Tree is empty.\n";
            return;
        }

        queue<Node*> q;

        q.push(root);
        cout << "\nTREE LEVELS\n";

        while(!q.empty()) {
            int size = q.size();
            for(int i = 0; i < size; i++) {

                Node* temp = q.front();
                q.pop();
                cout << temp->data.highestSellingPrice << "(" << temp->data.model << ") ";

                if(temp->left != NULL) q.push(temp->left);
                if(temp->right != NULL) q.push(temp->right);
            }

            cout << endl;
        }
    }
};

int main() {
    AVL tree;

    Laptop arr[] = {
        Laptop("Model 30", 30000, 25000),
        Laptop("Model 20", 20000, 15000),
        Laptop("Model 10", 10000, 8000),
        Laptop("Model 40", 40000, 32000),
        Laptop("Model 50", 50000, 42000),
        Laptop("Model 25", 25000, 20000),
        Laptop("Acer Nitro 5", 35000, 28000),
        Laptop("Model 45", 45000, 38000),
        Laptop("Model 60", 60000, 50000),
        Laptop("Model 55", 55000, 45000),
        Laptop("Model 70", 70000, 60000),
        Laptop("Model 31", 31000, 25000),
        Laptop("Model 05", 5000, 3000),
        Laptop("Model 06", 6000, 4000),
        Laptop("Dell G15", 35000, 30000)
    };

    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "\nINSERTION PHASE\n";

    for(int i = 0; i < n; i++) {
        tree.insert(arr[i]);
        tree.displayTree();
    }

    cout << "\nDUPLICATE TEST\n";
    tree.insert(Laptop("Acer Nitro 5", 35000, 27000));

    cout << "\nLOSS TEST\n";

    tree.insert(Laptop("HP Victus", 42000, 45000));

    cout << "\nCURRENT TREE\n";
    tree.display();
    tree.displayTree();

    cout << "\nRANGE SEARCH\n";
    tree.searchRange(60000, 25000);

    cout << "\nDELETION PHASE\n";
    tree.deleteByPrice(35000);

    cout << "\nFINAL TREE \n";

    tree.display();

    tree.displayTree();

    cout << "\nFINAL TRAVERSALS\n";

    cout << "\nINORDER: ";
    tree.display();

    return 0;
}
