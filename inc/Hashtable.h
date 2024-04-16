#ifndef ORDEREDLINKEDLIST_H
#define ORDEREDLINKEDLIST_H
#include <iostream>

class Hashtable
{
private:
  int hash(int v) const;
  int current_size;
  int max_capacity;
  double load_factor;
  int *table;

public:
	Hashtable();
	Hashtable(int);
	Hashtable(int, double);
	Hashtable(const Hashtable& other);
	Hashtable& operator=(const Hashtable& other);
	~Hashtable();

    int size() const;
    int capacity() const;
    double getLoadFactorThreshold() const;
    bool empty() const;
	void insert(const int value);
    void remove(int value);
    bool contains(int value) const;
    int indexOf(int value) const;
    void clear();
    int probe(int hash, int i) const;
    void resize(int new_capacity);
    static bool isPrime(int n);
    static int nextPrime(int n);
};
#endif
