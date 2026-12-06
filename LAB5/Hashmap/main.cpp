#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    string key;
    int value;
    Node* next;
    Node(string k, int v) {
        key = k;
        value = v;
        next = NULL;
    }
};

class HashTable {
    Node** table;
    int size;

public:
    HashTable(int s) {
        size = s;
        table = new Node*[size];
        for (int i = 0; i < size; i++)
            table[i] = NULL;
    }

    ~HashTable() {
        for (int i = 0; i < size; i++) {
            Node* current = table[i];
            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }

    int hashFunction(string key) {
        int sum = 0;
        for (int i = 0; i < (int)key.length(); i++)
            sum += key[i];
        return sum % size;
    }

    void insert(string key, int value) {
        int index = hashFunction(key);
        Node* current = table[index];
        while (current != NULL) {
            if (current->key == key) {
                current->value = value;
                return;
            }
            current = current->next;
        }
        Node* newNode = new Node(key, value);
        newNode->next = table[index];
        table[index] = newNode;
    }

    bool search(string key, int &value) {
        Node* current = table[hashFunction(key)];
        while (current != NULL) {
            if (current->key == key) {
                value = current->value;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool remove(string key) {
        int index = hashFunction(key);
        Node* current = table[index];
        Node* prev = NULL;
        while (current != NULL) {
            if (current->key == key) {
                if (prev == NULL)
                    table[index] = current->next;
                else
                    prev->next = current->next;
                delete current;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }

    void display() {
        for (int i = 0; i < size; i++) {
            cout << i << ": ";
            Node* current = table[i];
            while (current != NULL) {
                cout << "(" << current->key << ", " << current->value << ") -> ";
                current = current->next;
            }
            cout << "NULL" << endl;
        }
    }
};

int main() {
    HashTable a(10);

    cout << a.hashFunction("abc") << endl;
    cout << a.hashFunction("cab") << endl;
    cout << a.hashFunction("bac") << endl;
    cout << a.hashFunction("aaa") << endl;

    a.insert("abc", 1);
    a.insert("bac", 2);
    a.insert("aaa", 3);
    a.insert("cab", 4);

    a.display();

    int v;
    if (a.search("bac", v))
        cout << "bac = " << v << endl;

    a.remove("abc");
    a.display();

    return 0;
}
