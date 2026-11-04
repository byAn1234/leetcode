#include<iostream>
#include<stack>
#include<queue>
#include<vector>
#include<algorithm>
#include <memory>
using namespace std;

//622. 设计循环队列
class MyCircularQueue {
private:
    int *data;
    int head;   // 队首下标
    int tail;   // 下一个入队位置
    int count;  // 当前元素个数
    int cap;    // 容量

public:
    MyCircularQueue(int k) : head(0), tail(0), count(0), cap(k) {
        data = new int[k];
    }

    bool enQueue(int value) {
        if (isFull()) return false;

        data[tail] = value;
        tail = (tail + 1) % cap;
        ++count;
        return true;
    }

    bool deQueue() {
        if (isEmpty()) return false;

        head = (head + 1) % cap;
        --count;
        return true;
    }

    int Front() {
        if (isEmpty()) return -1;
        return data[head];
    }

    int Rear() {
        if (isEmpty()) return -1;
        return data[(tail - 1 + cap) % cap];//tail - 1可能越界, 应该先加cap再取余
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == cap;
    }
};



//232. 用栈实现队列
class MyQueue {
private:
    stack<int> instack;
    stack<int> outstack;
public:
    MyQueue(){
        
    }
    
    void push(int x) {
        instack.push(x);  
    }
    
    int pop() {
        if(outstack.empty()){
            while(!instack.empty()){
                outstack.push(instack.top());
                instack.pop();
            }
        }
        int temp = outstack.top();
        outstack.pop();
        return temp;
    }
    
    int peek() {
        if(outstack.empty()){
            while(!instack.empty()){
                outstack.push(instack.top());
                instack.pop();
            }
        }
        return outstack.top();
    }

    bool empty() {
        if(instack.empty() && outstack.empty()) return true;
        return false;
    }
};


//225. 用队列实现栈
class MyStack {
private:
    queue<int> q1, q2;
public:
    MyStack() {
        
    }
    
    void push(int x) {
        if(!q2.empty()) q2.push(x);
        else{
            q1.push(x);
        }
    }
    
    int pop() {
        if(empty()) return -1;
        queue<int> &hasN = q1.empty() ? q2 : q1;        
        queue<int> &noN = q1.empty() ? q1 : q2;
        while(hasN.size() != 1){
            noN.push(hasN.front());
            hasN.pop();
        }
        int top = hasN.front();
        hasN.pop();
        return top;
    }
    
    int top() {
        if(empty()) return -1;
        queue<int> &hasN = q1.empty() ? q2 : q1;        
        queue<int> &noN = q1.empty() ? q1 : q2;
        while(hasN.size() != 1){
            noN.push(hasN.front());
            hasN.pop();
        }
        int top = hasN.front();
        noN.push(top);
        hasN.pop();
        return top;
    }
    
    bool empty() {
        return (q1.empty() && q2.empty()) ? true : false;
    }
};

//155. 最小栈
class MinStack {
private:
    vector<int> v, vmin;
public:
    MinStack() {}

    void push(int value) {
        v.push_back(value);
        if (vmin.empty()) {
            vmin.push_back(value);
        } else {
            vmin.push_back(min(vmin.back(), value));
        }
    }

    void pop() {
        v.pop_back();
        vmin.pop_back();
    }

    int top() {
        return v.back();
    }

    int getMin() {
        return vmin.back();
    }
};

//641. 设计循环双端队列
class MyCircularDeque {
private:
    int *data;
    int head, tail;
    int size, cap;
public:
    MyCircularDeque(int k) : cap(k), data(new int[k]), head(0), tail(0), size(0){
        
    }
    
    bool insertFront(int value) {
        if(isFull()) return false;
        data[(head - 1 + cap) % cap] = value;
        head = (head - 1 + cap) % cap; //前移
        ++size;
        return true;
    }
    
    bool insertLast(int value) {
        if(isFull()) return false;
        data[tail] = value;
        tail = (tail + 1 + cap) % cap;  //后移        
        ++size;
        return true;
    }
    
    bool deleteFront() {
        if(isEmpty()) return false;
        head = (head + 1) % cap;
        --size;
        return true;
    }
    
    bool deleteLast() {
        if(isEmpty()) return false;
        tail = (tail - 1 + cap) % cap; 
        --size;
        return true;
    }
    
    int getFront() {
        if(isEmpty()) return -1;
        return data[head];
    }
    
    int getRear() {
        if(isEmpty()) return -1;
        return data[(tail - 1 + cap) % cap];
    }
    
    bool isEmpty() {
        return size == 0 ? true : false;
    }
    
    bool isFull() {
        return size == cap ? true : false;
    }
};


int main() {
    return 0;
}