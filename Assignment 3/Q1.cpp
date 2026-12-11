#include<iostream>
using namespace std;
enum State {OCCUPIED, EMPTY};

string* arr = new string[20];
State* state = new State[20];
int tableSize=20;
int words=0;
int* probes = new int[20];

int hashIndex(int i, int key);

void init() {
    for(int i=0; i<tableSize; i++) {
        arr[i]="";
        state[i]=EMPTY;
        probes[i]=0;
    }
}
int nextPrime(int num) {

    num++;

    while(true) {

        bool prime = true;

        for(int i=2; i*i<=num; i++) {

            if(num%i==0) {
                prime = false;
                break;
            }
        }

        if(prime)
            return num;

        num++;
    }
}

void loadFactor() {
    if (double(words)/double(tableSize) > 0.7) {

        int newTableSize = nextPrime(2*tableSize);

        string* newarr = new string[newTableSize];
        State* newstate = new State[newTableSize];
        int* newprobes = new int[newTableSize];

        for(int i=0; i<newTableSize; i++) {
            newarr[i] = "";
            newstate[i] = EMPTY;
            newprobes[i] = 0;
        }

        int oldSize = tableSize;
        for(int i=0; i<oldSize; i++) {
            if(state[i] == OCCUPIED) {

                int key = 28;
                for(int j=0; j<arr[i].length(); j++) key += int(arr[i][j]);

                int probe = 0;
                for(int k=0; k<newTableSize; k++) {

                    int index = hashIndex(k, key);

                    probe++;

                    if(newstate[index] == EMPTY) {

                        newarr[index] = arr[i];
                        newstate[index] = OCCUPIED;
                        newprobes[index] = probe;

                        break;
                    }
                }
            }
        }

        delete[] arr;
        delete[] state;
        delete[] probes;

        arr = newarr;
        state = newstate;
        probes = newprobes;

        tableSize = newTableSize;
    }
}

int h1(int key) { return key%tableSize; } 

//25k-0876 = 2+5+8+7+6=28
int h2(int key) { return 7-(key%7); }

int hashIndex(int i, int key) {
    return (h1(key) + i*h2(key))%tableSize;
}

void insert(string word) {
    int key=28;
    for(int i=0; i<word.length(); i++) key+=int(word[i]);
    int probe=0;
    for(int i=0; i<tableSize; i++) {
        int index = hashIndex(i, key);
        probe++;
        if (state[index] == EMPTY) {
            arr[index] = word;
            state[index] = OCCUPIED;
            probes[index] = probe;
            words++;
            loadFactor();
            return;
        }
    }
}

void radixSort(string arr[], int n, int mx) {
    int place=1;
    while(mx/place>0) {
        string bucket[10][n];
        int count[10];
        for(int i=0; i<10; i++) count[i]=0;

        for(int i=0; i<n; i++) {
            int digit=((arr[i].length())/place)%10;
            bucket[digit][count[digit]]=arr[i];
            count[digit]++;
        }

        int index=0;
        for(int i=0; i<10; i++) {
            for (int j=0; j<count[i]; j++) {
                arr[index]=bucket[i][j];
                index++;
            }
        }
        place*=10;
    }
}

pair<int, int> search(string word) {
    int probes=0;
    int key=28;
    for(int i=0; i<word.length(); i++) {
        key+=int(word[i]);
    }

    for(int i=0; i<tableSize; i++) {
        int hashval=hashIndex(i, key);
        probes++;
        if(state[hashval] == OCCUPIED && arr[hashval] == word) {
            return {hashval, probes};
        }
    }
    cout << "not memorized\n";
    return {-1, -1};
}

void display() {
    for(int i=0; i<tableSize; i++) {
        if (state[i]==OCCUPIED) {
            cout << i << ": " << arr[i] << " | length: " << arr[i].length() << " | probes: " << probes[i] << "\n"; 
        }
    }
    cout << "Table size: " << tableSize << "\n";
    cout << "Total number of words: " << words << "\n";
    cout << "Current load factor: " << double(words)/double(tableSize) << "\n";
}

int main () {
    init();
    string array[] = {"Kindness", "Politeness", "Understandable", "Empathy", "Knowledge", "Gratitude", "Patience", "Righteous", "Appreciate", "Easy"};
    int mx=0;
    for(auto x: array) {
        if (x.length()>mx) mx=x.length();
    }

    radixSort(array, size(array), mx);

    for(auto x: array) {
        insert(x);
    }

    cout << "Empathy: ";
    pair<int, int>p=search("Empathy");
    if (p.first!=-1 && p.second!=-1) {
        cout << "Index: " << p.first << " | Probes: " << p.second << "\n";
    }

    cout << "Courage: ";
    p=search("Courage");
    if (p.first!=-1 && p.second!=-1) {
        cout << "Index: " << p.first << " | Probes: " << p.second << "\n";
    }

    display();
}
