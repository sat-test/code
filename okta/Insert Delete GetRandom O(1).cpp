/*
Implement the RandomizedSet class:

RandomizedSet() Initializes the RandomizedSet object.
bool insert(int val) Inserts an item val into the set if not present. Returns true if the item was not present, false otherwise.
bool remove(int val) Removes an item val from the set if present. Returns true if the item was present, false otherwise.
int getRandom() Returns a random element from the current set of elements (it's guaranteed that at least one element exists when this method is called). Each element must have the same probability of being returned.
You must implement the functions of the class such that each function works in average O(1) time complexity.

 

Example 1:

Input
["RandomizedSet", "insert", "remove", "insert", "getRandom", "remove", "insert", "getRandom"]
[[], [1], [2], [2], [], [1], [2], []]
Output
[null, true, false, true, 2, true, false, 2]
*/

class RandomizedSet {
private:
    vector<int> vec;
    unordered_map<int, int> m;
public:
    RandomizedSet() {
        
    }
    
    bool insert(int val) {
        if(m.find(val) == m.end()) {
            vec.push_back(val);
            m[val] = vec.size()-1;
            return true;
        }
        return false;
    }
    
    bool remove(int val) {
        if(m.find(val) == m.end()) {
            return false;
        }
        int pos = m[val];
        int lastVal = vec.back();
        vec[pos] = lastVal;
        m[lastVal] = pos;
        m.erase(val);
        vec.pop_back();
        return true;
    }
    
    int getRandom() {
        int n = vec.size();
        int ind = rand() % n;
        return vec[ind];
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */
