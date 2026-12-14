#include<iostream>

class HashTableEntry {
public:
    int key;
    int value;

    HashTableEntry(int k, int v) : key(k), value(v) {}
};

// Linear probing
class HashMapTable {
private:
    static const int TABLE_SIZE = 10;
    HashTableEntry **table;

public:
    HashMapTable() {
        table = new HashTableEntry*[TABLE_SIZE]();
    }

    int HashFunc(int k) {
        return k % TABLE_SIZE;
    }

    void Insert(int k, int v) {
        int hash = HashFunc(k);
        while (table[hash] != NULL && table[hash]->key != k) {
            hash = (hash + 1) % TABLE_SIZE;
        }

        if (table[hash] != NULL) {
            delete table[hash];
        }
        table[hash] = new HashTableEntry(k, v);
    }

    int SearchKey(int k) {
        int hash = HashFunc(k);
        while (table[hash] != NULL && table[hash]->key != k) {
            hash = (hash + 1) % TABLE_SIZE;
        }

        if (table[hash] == NULL) {
            return -1;
        } else {
            return table[hash]->value;
        }
    }

    void Remove(int k) {
        int hash = HashFunc(k);
        while (table[hash] != NULL) {
            if (table[hash]->key == k) {
                delete table[hash];
                table[hash] = NULL;
                return;
            }
            hash = (hash + 1) % TABLE_SIZE;
        }
    }

    void PrintTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (table[i] != NULL) {
                std::cout << "Index " << i << ": Key=" << table[i]->key << ", Value=" << table[i]->value << std::endl;
            } else {
                std::cout << "Index " << i << ": Empty" << std::endl;
            }
        }
    }

    ~HashMapTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (table[i] != NULL) {
                delete table[i];
            }
        }
        delete[] table;
    }
};

int main() {
    HashMapTable hashTable;

    hashTable.Insert(0, 10);
    hashTable.Insert(2, 20);
    hashTable.Insert(11, 30);

    std::cout << "Hash Table After Insertions:" << std::endl;
    hashTable.PrintTable();

    int value = hashTable.SearchKey(2);
    if (value != -1) {
        std::cout << "Value for key 2: " << value << std::endl;
    } else {
        std::cout << "Key 2 not found." << std::endl;
    }

    hashTable.Remove(2);

    std::cout << "Hash Table After Removal:" << std::endl;
    hashTable.PrintTable();

    return 0;
}
