#pragma once

#include <vector>
#include <map>
#include <unordered_map>
#include <stddef.h>

class Node {
    int id;
    float prio;

    Node(int id, float prio) : id(id), prio(prio) {}
};

template <typename T>
class Heap
{
private:
    std::vector<Node> content;
    std::unordered_map<T, size_t> indices;

public:
    Heap();
    Heap(std::vector<T> elems, std::vector<int> priorities);
    bool push(T e, int prio);
    T popMin();
    void dec_prio(T e, int prio);
    bool isEmpty();
    size_t size();

private:
    void swap(int v, int w);
    void sinkDown(int v);
    void bubbleUp(int v);
    int parent(int v);
    int l_Child(int v);
    int r_Child(int v);
};
