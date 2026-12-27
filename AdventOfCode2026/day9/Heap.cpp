#include <stdexcept>
#include "Heap.h"

template <class T>
Heap<T>::Heap() : content(), indices()
{ }

template <class T>
Heap<T>::Heap(std::vector<T> elems, std::vector<int> priorities) : content(), indices()
{
    if (elems.size() != priorities.size())
        throw std::runtime_error("Input array not the sam size");

    for (size_t i = 0; i < elems.size(); i++)
    {
        push(elems[i], priorities[i]);
    }
}

template <class T>
bool Heap<T>::push(T v, int prio)
{
    handle = content.size();
    if (!indices.insert_or_assign(v, handle).second) { // element already exists
        return false;
    }

    content.push_back(Node(v, prio));
    bubbleUp(size() - 1);
    return true;
}

template <class T>
T Heap<T>::popMin()
{
    int tmp = content[0].id;

    swap(0, size() - 1);
    content.pop_back();
    indices.erase(tmp);
    sinkDown(0);

    return tmp;
}

template <class T>
void Heap<T>::dec_prio(T v, int prio)
{
    if (!indices.contains(v)) return;
    int i = indices[v];
    Node &n = content[i];

    long oldPrio = n.prio;
    n.prio = prio;

    if (prio < oldPrio) {
        bubbleUp(i);
    } else {
        sinkDown(i);
    }
}

template <class T>
bool Heap<T>::isEmpty()
{
    return size() == 0;
}

template <class T>
size_t Heap<T>::size()
{
    return this->content.size();
}

template <class T>
void Heap<T>::swap(int v, int w)
{
    Node tmp = content[v];
    indices[tmp.id] = w;
    indices[content[w].id] = v;
    content[v] = content[w];
    content[w] = tmp;
}

template <class T>
void Heap<T>::bubbleUp(int v)
{
    if (v != 0 && content[v].prio < content[parent(v)].prio)
    {
        swap(v, parent(v));
        bubbleUp(parent(v));
    }
}

template <class T>
void Heap<T>::sinkDown(int v)
{
    int uL = l_Child(v);
    int uR = r_Child(v);
    int u = v;

    if (uL < size() && content[uL].prio < content[u].prio)
    {
        u = uL;
    }
    if (uR < size() && content[uR].prio < content[u].prio)
    {
        u = uR;
    }

    if (u != v)
    {
        swap(u, v);
        sinkDown(u);
    }
}

template <class T>
int Heap<T>::parent(int v)
{
    return (v - 1) / 2;
}

template <class T>
int Heap<T>::l_Child(int v)
{
    return 2 * v + 1;
}

template <class T>
int Heap<T>::r_Child(int v)
{
    return 2 * v + 2;
}
