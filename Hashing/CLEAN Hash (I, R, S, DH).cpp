#include <iostream>

class HashTableEntry {
public:
    int key;
    int value;
    bool deleted;

    HashTableEntry(int k, int v) : key(k), value(v), deleted(false) {}
};

// Double hashing
class HashMapTable {
private:
    static const int TABLE_SIZE = 11;
    HashTableEntry** table;

    int HashFunc1(int k) {
        return k % TABLE_SIZE;
    }

    int HashFunc2(int k) {
        return 7 - (k % 7);
    }

public:
    HashMapTable() {
        table = new HashTableEntry*[TABLE_SIZE]();
    }

    int DoubleHashFunc(int k, int i) {
        return (HashFunc1(k) + i * HashFunc2(k)) % TABLE_SIZE;
    }

    void Insert(int k, int v) {
        int i = 0;
        int hash = HashFunc1(k);

        while (table[hash] != nullptr && !table[hash]->deleted) {
            i++;
            hash = DoubleHashFunc(k, i);
        }

        table[hash] = new HashTableEntry(k, v);
    }

    int SearchKey(int k) {
        int i = 0;
        int hash = HashFunc1(k);

        while (table[hash] != nullptr) {
            if (!table[hash]->deleted && table[hash]->key == k) {
                return table[hash]->value;
            }
            i++;
            hash = DoubleHashFunc(k, i);
        }

        return -1;
    }

    void Remove(int k) {
        int i = 0;
        int hash = HashFunc1(k);

        while (table[hash] != nullptr) {
            if (!table[hash]->deleted && table[hash]->key == k) {
                table[hash]->deleted = true;
                return;
            }
            i++;
            hash = DoubleHashFunc(k, i);
        }
    }

    void PrintTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (table[i] != nullptr && !table[i]->deleted) {
                std::cout << "Index " << i << ": Key=" << table[i]->key << ", Value=" << table[i]->value << std::endl;
            } else {
                std::cout << "Index " << i << ": Empty" << std::endl;
            }
        }
    }

    ~HashMapTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (table[i] != nullptr) {
                delete table[i];
            }
        }
        delete[] table;
    }
};

int main() {
    HashMapTable hashTable;

    hashTable.Insert(20, 10);
    hashTable.Insert(34, 20);
    hashTable.Insert(45, 30);
    hashTable.Insert(70, 40);
    hashTable.Insert(56, 50);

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
