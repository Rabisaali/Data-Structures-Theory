#include<iostream>
#include<cctype>
using namespace std;

class Node {
    public:
        string courseCode;
        string* arr;
        int total;
        Node* next;

        Node() {
            arr = NULL;
            total = 0;
            next = NULL;
        }

        Node(string c, int n, string* a) {
            courseCode = c;
            total = n;
            arr = new string[n];

            for(int i=0; i<n; i++) {
                arr[i] = a[i];
            }
            next = NULL;
        }
};

Node** hashTable = new Node*[7]();
int tableSize = 7;
int words = 0;

int hashFun(string course) {

    int key = 0;

    for(int i=0; i<course.length(); i++) {

        if(isdigit(course[i])) {
            key += course[i] - '0';
        }
    }

    return key % tableSize;
}

int nextPrime(int num) {

    num++;

    while(true) {

        bool prime = true;

        for(int i=2; i*i<=num; i++) {
            if(num%i == 0) {
                prime = false;
                break;
            }
        }

        if(prime) return num;

        num++;
    }
}

void rehash() {

    if(double(words)/tableSize > 0.7) {

        int newSize = nextPrime(2*tableSize);

        Node** newTable = new Node*[newSize]();

        Node** oldTable = hashTable;
        int oldSize = tableSize;

        hashTable = newTable;
        tableSize = newSize;

        for(int i=0; i<oldSize; i++) {
            Node* curr = oldTable[i];

            while(curr != NULL) {

                Node* nextNode = curr->next;

                curr->next = NULL;

                int index = hashFun(curr->courseCode);

                if(hashTable[index] == NULL) {
                    hashTable[index] = curr;
                }

                else {
                    Node* temp = hashTable[index];

                    while(temp->next != NULL) temp = temp->next;

                    temp->next = curr;
                }
                curr = nextNode;
            }
        }
        delete[] oldTable;
    }
}

void insert(string code, string* names, int count) {

    Node* n = new Node(code, count, names);

    int idx = hashFun(code);

    if(hashTable[idx] == NULL) {
        hashTable[idx] = n;
    }

    else {
        Node* curr = hashTable[idx];

        while(curr->next != NULL) curr = curr->next;

        curr->next = n;
    }
    words++;

    rehash();
}

int partition(int low, int high, Node* arr[]) {

    int pivot = arr[high]->total;
    int i = low-1;

    for(int j=low; j<high; j++) {

        if(arr[j]->total < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i+1], arr[high]);

    return i+1;
}

void quicksort(int low, int high, Node* arr[]) {

    if(low < high) {

        int index = partition(low, high, arr);

        quicksort(low, index-1, arr);
        quicksort(index+1, high, arr);
    }
}


void display() {

    for(int i=0; i<tableSize; i++) {
        cout << "\nIndex " << i << ": ";

        Node* curr = hashTable[i];

        int count = 0;

        if(curr == NULL) {
            cout << "EMPTY";
        }

        while(curr != NULL) {

            cout << "\n  Course: " << curr->courseCode;
            cout << "\n  Students: ";

            for(int j=0; j<curr->total; j++) {
                cout << curr->arr[j];

                if(j != curr->total-1) cout << ", ";
            }
            cout << "\n  Total students: " << curr->total;
            curr = curr->next;
        }
    }

    cout << "\nTable size: " << tableSize;
    cout << "\nTotal courses: " << words;
    cout << "\nLoad factor: " << double(words)/tableSize << "\n";
}


int main() {

    Node* courses[6];

    string s1[] = {"Ali", "Maria"};
    string s2[] = {"Hassan"};
    string s3[] = {"Basheer", "Kamran"};
    string s4[] = {"Abdullah", "Ayesha", "Sana"};
    string s5[] = {"Fatima", "Saleem", "Saif", "Aftab"};
    string s6[] = {"Talha", "Khalid"};

    courses[0] = new Node("CS1001", 2, s1);
    courses[1] = new Node("CS102", 1, s2);
    courses[2] = new Node("CS103", 2, s3);
    courses[3] = new Node("CS104", 3, s4);
    courses[4] = new Node("CS105", 4, s5);
    courses[5] = new Node("CS502", 2, s6);

    quicksort(0, 5, courses);

    cout << "Courses after sorting:\n";

    for(int i=0; i<6; i++) {
        cout << courses[i]->courseCode << " | Students: " << courses[i]->total << "\n";
    }

    for(int i=0; i<6; i++) {
        insert(courses[i]->courseCode, courses[i]->arr, courses[i]->total);
    }


    for(int i=0; i<6; i++) {
        delete[] courses[i]->arr;
        delete courses[i];
    }

    cout << "\nHASH TABLE\n";

    display();

    return 0;
}
