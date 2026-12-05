/*
Design a data structure that follows the constraints of a Least Recently Used (LRU) cache.

Implement the LRUCache class:

LRUCache(int capacity) Initialize the LRU cache with positive size capacity.
int get(int key) Return the value of the key if the key exists, otherwise return -1.
void put(int key, int value) Update the value of the key if the key exists. Otherwise, add the key-value pair to the cache. If the number of keys exceeds the capacity from this operation, evict the least recently used key.
The functions get and put must each run in O(1) average time complexity.
*/

class Node {
public:
    int key;
    int value;
    Node *left;
    Node *right;

    Node(int key, int value) {
        this-> key = key;
        this-> value = value;
        this-> left = nullptr;
        this-> right = nullptr;
    }
};

class LRUCache {
private: 
    Node *head;
    Node *tail;
    int capacity;
    unordered_map<int, Node*> m;

    void addNode(Node* n1, Node *n2, Node *node) {
        node-> left = n1;
        node-> right = n2;
        n1-> right = node;
        n2-> left = node;
    }

    void deleteNode(Node *node) {
        node-> left-> right = node-> right;
        node-> right-> left = node-> left;
    }

public:
    LRUCache(int capacity) {
        this-> capacity = capacity;
        head = new Node(-1, -1);
        tail = new Node(-1, -1);
        head-> right = tail;
        tail-> left = head;
        m.clear();
    }
    
    int get(int key) {
        if(m.find(key) == m.end()) {
            return -1;
        }
        Node *node = m[key];
        deleteNode(node);
        addNode(head, head-> right, node);
        return node-> value;
    }
    
    void put(int key, int value) {
        if(m.find(key) != m.end()) {
            Node *node = m[key];
            node-> value = value;
            deleteNode(node);
            addNode(head, head-> right, node);
            return;
        }
        if(m.size() == capacity) {
            Node *last = tail-> left;
            m.erase(last-> key);
            deleteNode(last);
            delete last;
        }
        Node *node = new Node(key, value);
        addNode(head, head-> right, node);
        m[key] = node;
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */
