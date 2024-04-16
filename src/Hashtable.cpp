#include "Hashtable.h"
#include <iostream>

int Hashtable::hash(int v) const{
   return v % capacity();
}

Hashtable::Hashtable()
{
    current_size = 0;
    max_capacity = 17;
    load_factor = 0.65;
    table = new int[max_capacity];
    for(int i = 0; i < max_capacity; i++){
        table[i] = 0;
    }
}

Hashtable::Hashtable(int capacity)
{
    current_size = 0;
    max_capacity = capacity;
    load_factor = 0.65;

    table = new int[max_capacity];

    for(int i = 0; i < max_capacity; i++){
        table[i] = 0;
    }
}

Hashtable::Hashtable(int capacity, double threshold)
{
    current_size = 0;
    max_capacity = capacity;
    load_factor = threshold;

    table = new int[max_capacity];

    for(int i = 0; i < max_capacity; i++){
        table[i] = 0;
    }
}

Hashtable::Hashtable(const Hashtable& other)
{
    if(this != &other) {
        current_size = other.current_size;
        max_capacity = other.max_capacity;
        load_factor = other.load_factor;

        table = new int[max_capacity];

        for (int i = 0; i < max_capacity; i++) {
            table[i] = 0;
        }

        for (int i = 0; i < max_capacity; i++) {
            if(other.table[i] != 0 && other.table[i] != -1){
                table[i] = other.table[i];
            }
        }
    }
    else{
        std::cout << "Copying from itself" << std::endl;
    }
}

Hashtable& Hashtable::operator=(const Hashtable& other)
{
    if(this != &other){
        delete[] table;
        current_size = other.current_size;
        max_capacity = other.max_capacity;
        load_factor = other.load_factor;

        table = new int[max_capacity];

        for (int i = 0; i < current_size; i++) {
            table[i] = other.table[i];
        }
    }
    else{
        std::cout << "Self Assignment" << std::endl;
    }
    return *this;
}


Hashtable::~Hashtable()
{
    current_size = 0;
    delete[] table;
}

int Hashtable::size() const
{
    return current_size;
}

int Hashtable::capacity() const
{
    return max_capacity;
}
double Hashtable::getLoadFactorThreshold() const
{
   return load_factor;
}

bool Hashtable::empty() const
{
    return current_size == 0;
}

void Hashtable::insert(int value) {
    int hash_index = hash(value);
    int bucket_index = hash_index;
    int num_probes = 0;

    while (table[bucket_index] != 0 && num_probes < max_capacity) {
        bucket_index = probe(hash_index, ++num_probes);
    }

    if(table[bucket_index] == 0){
        table[bucket_index] = value;
    }

    ++current_size;

    double current_load = static_cast<double>(current_size) / max_capacity;
    if(current_load > load_factor){
        int new_capacity = nextPrime(max_capacity * 2);
        resize(new_capacity);
    }
}

void Hashtable::remove(int value)
{
    int index = indexOf(value);

    if(index != -1){
        table[index] = -1;
        --current_size;
    }
}

bool Hashtable::contains(int value) const{
    int index = hash(value);
    int bucket_index = index;
    int num_probes = 0;


    while(table[bucket_index] != 0 && num_probes < max_capacity && table[bucket_index] != value){
        bucket_index = probe(index, ++num_probes);
    }

    int table_value = table[bucket_index];

    return table_value == value;
}

int Hashtable::indexOf(int value) const
{
    int index = hash(value);
    int bucket_index = index;
    int num_probes = 0;

    while(table[bucket_index] != 0 && num_probes < max_capacity){
        if(table[bucket_index] == value){
            return bucket_index;
        }
        bucket_index = probe(index, ++num_probes);
    }

//    for(int i = 0; i < max_capacity; i++){
//        std::cout << i << ": " << table[i] << std::endl;
//    }
    return -1;
}

void Hashtable::clear()
{
    delete[] table;
    current_size = 0;
    max_capacity = 17;
    table = new int[max_capacity];

    for (int i = 0; i < max_capacity; ++i) {
        table[i] = 0;
    }
}


int Hashtable::probe(int hash, int i) const {
    int c1 = 0;
    int c2 = 1;
    int total = (hash + (c1 * i) + (c2 * (i * i))) % max_capacity;
    return total;
}

void Hashtable::resize(int new_capacity) {

    int* expanded_ht = new int[new_capacity]();
    int old_capacity = max_capacity;
    max_capacity = new_capacity;

    for (int i = 0; i < old_capacity; ++i) {
        int table_value = table[i];
        if (table_value != 0 && table_value != -1) {
            int temp_index = table[i] % new_capacity;
            int probes = 0;

            while (expanded_ht[temp_index] != 0) {
                temp_index = probe(temp_index, ++probes);
            }

            expanded_ht[temp_index] = table_value;
        }
    }

    delete[] table;
    table = expanded_ht;
}



bool Hashtable::isPrime(int n){
   if(n <= 1){
       return false;
   }

   if(n <= 3){
       return true;
   }

   for(int i = 2; i * i <=n; i++){
       if(n % i == 0){
           return false;
       }
   }

   return true;
}

int Hashtable::nextPrime(int n){
   while(!isPrime(n)){
       n++;
   }
   return n;
}
