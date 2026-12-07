/*
Design and implement a data structure for a Least Frequently Used (LFU) cache.

Implement the LFUCache class:

LFUCache(int capacity) Initializes the object with the capacity of the data structure.
int get(int key) Gets the value of the key if the key exists in the cache. Otherwise, returns -1.
void put(int key, int value) Update the value of the key if present, or inserts the key if not already present. When the cache reaches its capacity, it should invalidate and remove the least frequently used key before inserting a new item. For this problem, when there is a tie (i.e., two or more keys with the same frequency), the least recently used key would be invalidated.
To determine the least frequently used key, a use counter is maintained for each key in the cache. The key with the smallest use counter is the least frequently used key.

When a key is first inserted into the cache, its use counter is set to 1 (due to the put operation). The use counter for a key in the cache is incremented either a get or put operation is called on it.

The functions get and put must each run in O(1) average time complexity.

*/

class Node {
public:
    int key;
    int value;
    int freq;
    Node *left;
    Node *right;

    Node(int key, int value) {
        this-> key = key;
        this-> value = value;
        this->freq = 1;
        this->left = nullptr;
        this->right = nullptr;
    }
};
class LFUCache {
private:
    int capacity;
    int minFreq;
    unordered_map<int, Node*> keyNode;
    unordered_map<int, pair<Node*, Node*>> freqList;

    void addNode(Node *node, int freq) {
        if(freqList.find(freq) == freqList.end()) {
            Node *head = new Node(-1, -1);
            Node *tail = new Node(-1, -1);
            head-> right = tail;
            tail-> left = head;
            freqList[freq] = {head, tail};
        }
        Node *head = freqList[freq].first;
        node-> right = head-> right;
        node-> left = head;
        head-> right-> left = node;
        head-> right = node;
    }

    void removeNode(Node *node) {
        if(!node)   return;
        Node* prevNode = node-> left;
        Node* nextNode = node-> right;
        prevNode-> right = nextNode;
        nextNode-> left = prevNode;
    }

    void updateFreq(Node *node) {
        int oldFreq = node-> freq;
        node-> freq++;
        removeNode(node);
        if(freqList[oldFreq].first-> right == freqList[oldFreq].second) {
            freqList.erase(oldFreq);
            if(minFreq == oldFreq) {
                minFreq++;
            }
        }
        addNode(node, node-> freq);
    }

public:
    LFUCache(int capacity) {
        this-> capacity = capacity;
        minFreq = 0;
    }
    
    int get(int key) {
        if(keyNode.find(key) == keyNode.end()) {
            return -1;
        }
        Node *node = keyNode[key];
        updateFreq(node);
        return node-> value;
    }
    
    void put(int key, int value) {
        if(capacity == 0) {
            return;
        }
        if(keyNode.find(key) != keyNode.end()) {
            Node *node = keyNode[key];
            node-> value = value;
            updateFreq(node);
            return;
        }

        if(keyNode.size() == capacity) {
            Node* nodeToRemove = freqList[minFreq].second-> left;
            keyNode.erase(nodeToRemove-> key);
            removeNode(nodeToRemove);
            if(freqList[minFreq].first-> right == freqList[minFreq].second) {
                freqList.erase(minFreq);
            }
            delete nodeToRemove;
        }

        Node *newNode = new Node(key, value);
        keyNode[key] = newNode;
        minFreq = 1;
        addNode(newNode, 1);
    }
};

/**
 * Your LFUCache object will be instantiated and called as such:
 * LFUCache* obj = new LFUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */
