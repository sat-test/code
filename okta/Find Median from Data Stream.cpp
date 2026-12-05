/*
he median is the middle value in an ordered integer list. If the size of the list is even, there is no middle value, and the median is the mean of the two middle values.

For example, for arr = [2,3,4], the median is 3.
For example, for arr = [2,3], the median is (2 + 3) / 2 = 2.5.
Implement the MedianFinder class:

MedianFinder() initializes the MedianFinder object.
void addNum(int num) adds the integer num from the data stream to the data structure.
double findMedian() returns the median of all elements so far. Answers within 10-5 of the actual answer will be accepted.
 
Example 1:

Input
["MedianFinder", "addNum", "addNum", "findMedian", "addNum", "findMedian"]
[[], [1], [2], [], [3], []]
Output
[null, null, null, 1.5, null, 2.0]

*/

class MedianFinder {
private:
    priority_queue<int> pql;
    priority_queue<int, vector<int>, greater<int>> pqs;
public:
    MedianFinder() {
        
    }
    
    void addNum(int num) {
        pql.push(num);
        pqs.push(pql.top());
        pql.pop();
        if(pqs.size() > pql.size()) {
            pql.push(pqs.top());
            pqs.pop();
        }
    }
    
    double findMedian() {
        if(pql.size() > pqs.size()) {
            return pql.top();
        }
        return ((double) pql.top() + pqs.top()) / 2.0;
    }
};

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */
