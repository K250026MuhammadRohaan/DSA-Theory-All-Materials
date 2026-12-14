#include <iostream>

class HashTableEntry {
public:
    int key;
    int value;
    HashTableEntry* next;

    HashTableEntry(int k, int v) : key(k), value(v), next(nullptr) {}
};

// Separate chaining with resizing
class HashMapTable {
private:
    static const int INITIAL_TABLE_SIZE = 10;
    int TABLE_SIZE;
    HashTableEntry** table;
    int elementsCount;

public:
    HashMapTable() : TABLE_SIZE(INITIAL_TABLE_SIZE), elementsCount(0) {
        table = new HashTableEntry*[TABLE_SIZE]();
    }

    int HashFunc(int k) {
        return k % TABLE_SIZE;
    }

    double LoadFactor() const {
        return 1.0 * elementsCount / TABLE_SIZE;
    }

    void ResizeTable(int newSize) {
        HashTableEntry** newTable = new HashTableEntry*[newSize]();

        for (int i = 0; i < TABLE_SIZE; ++i) {
            HashTableEntry* current = table[i];
            while (current != nullptr) {
                int newHash = current->key % newSize;
                HashTableEntry* next = current->next;
                current->next = newTable[newHash];
                newTable[newHash] = current;
                current = next;
            }
        }
        delete[] table;
        table = newTable;
        TABLE_SIZE = newSize;
    }

    void Insert(int k, int v) {
        int hash = HashFunc(k);
        HashTableEntry* newEntry = new HashTableEntry(k, v);

        if (table[hash] == nullptr) {
            table[hash] = newEntry;
        } else {
            HashTableEntry* current = table[hash];
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newEntry;
        }

        elementsCount++;

        if (LoadFactor() > 0.7) {
            int newSize = TABLE_SIZE * 2;
            ResizeTable(newSize);
        }
    }

    int SearchKey(int k) {
        int hash = HashFunc(k);
        HashTableEntry* current = table[hash];
        while (current != nullptr) {
            if (current->key == k) {
                return current->value;
            }
            current = current->next;
        }

        return -1;
    }

    void Remove(int k) {
        int hash = HashFunc(k);
        HashTableEntry* current = table[hash];
        HashTableEntry* prev = nullptr;

        while (current != nullptr && current->key != k) {
            prev = current;
            current = current->next;
        }

        if (current != nullptr) {
            if (prev != nullptr) {
                prev->next = current->next;
            } else {
                table[hash] = current->next;
            }
            delete current;
            elementsCount--;
        }
    }

    void PrintTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            std::cout << "Index " << i << ": ";
            HashTableEntry* current = table[i];
            while (current != nullptr) {
                std::cout << "Key=" << current->key << ", Value=" << current->value << " -> ";
                current = current->next;
            }
            std::cout << "Null" << std::endl;
        }
    }

    ~HashMapTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            HashTableEntry* current = table[i];
            while (current != nullptr) {
                HashTableEntry* next = current->next;
                delete current;
                current = next;
            }
            table[i] = nullptr;
        }
        delete[] table;
    }
};

int main() {
    HashMapTable hashTable;

    hashTable.Insert(0, 10);
    hashTable.Insert(10, 20);
    hashTable.Insert(20, 40);
    hashTable.Insert(29, 30);

    std::cout << "Hash Table After Insertions:" << std::endl;
    hashTable.PrintTable();

    int value = hashTable.SearchKey(20);
    if (value != -1) {
        std::cout << "Value for searched key is: " << value << std::endl;
    } else {
        std::cout << "Key not found." << std::endl;
    }
}
