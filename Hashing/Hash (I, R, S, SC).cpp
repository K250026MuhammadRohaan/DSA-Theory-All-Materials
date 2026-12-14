#include <iostream>

// HashTableEntry class define kartay hain. Yeh individual entries ko represent karega jo hash table me store hoti hain.
class HashTableEntry {
public:
    int key; // Key jo identify karti hai kis item ka data hai.
    int value; // Value jo key se associated hai.
    HashTableEntry* next; // Pointer jo linked list ka next node point karega agar collision ho.

    // Constructor jo key aur value set kare aur next ko initially nullptr set kare.
    HashTableEntry(int k, int v) : key(k), value(v), next(nullptr) {}
};

// HashMapTable class define kar rahay hain jo hash table implement karegi.
class HashMapTable {
private:
    static const int INITIAL_TABLE_SIZE = 10; // Initial size of hash table (fixed size shuru me).
    int TABLE_SIZE; // Hash table ka current size jo resize hone ke baad badal sakta hai.
    HashTableEntry** table; // Pointer array jo hash table ko store karega (array of linked lists).
    int elementsCount; // Kitne elements currently hash table me hain.

public:
    // Constructor jo table initialize karega aur starting size set karega.
    HashMapTable() : TABLE_SIZE(INITIAL_TABLE_SIZE), elementsCount(0) {
        table = new HashTableEntry*[TABLE_SIZE](); // Dynamically array create aur saari values null set ki gayi hain.
    }

    // Hash function jo key ko hash table ke index me convert karega.
    int HashFunc(int k) {
        return k % TABLE_SIZE; // Modulus operator use karke index calculate karte hain.
    }

    // Load factor calculate karte hain jo elements ka ratio table ke size ke sath batata hai.
    double LoadFactor() const {
        return 1.0 * elementsCount / TABLE_SIZE; // Total elements ko table size se divide karte hain.
    }

    // Hash table resize karte hain jab load factor zyada ho.
    void ResizeTable(int newSize) {
        // Naya table array create karte hain.
        HashTableEntry** newTable = new HashTableEntry*[newSize]();

        // Purani table ke saare elements naye table me rehash karte hain.
        for (int i = 0; i < TABLE_SIZE; ++i) {
            HashTableEntry* current = table[i];
            while (current != nullptr) {
                int newHash = current->key % newSize; // Naya index naye size ke hash ke mutabiq calculate karte hain.
                HashTableEntry* next = current->next; // Current ka next store karte hain kyunki current move karega.
                current->next = newTable[newHash]; // Naye table ke corresponding index me insert karte hain.
                newTable[newHash] = current; // Current ko naye table ke index me add karte hain.
                current = next; // Linked list ke agle node par move karte hain.
            }
        }
        delete[] table; // Purane table ko free karte hain memory save karne ke liye.
        table = newTable; // Nayi table ko current table bana dete hain.
        TABLE_SIZE = newSize; // Table size update karte hain.
    }

    // Hash table me ek naya key-value pair insert karte hain.
    void Insert(int k, int v) {
        int hash = HashFunc(k); // Key ka corresponding hash index calculate karte hain.
        HashTableEntry* newEntry = new HashTableEntry(k, v); // Nayi entry create karte hain.

        // Agar calculated index pe kuch nahi hai, directly insert karte hain.
        if (table[hash] == nullptr) {
            table[hash] = newEntry;
        } else {
            // Agar collision ho, linked list ke end me add karte hain.
            HashTableEntry* current = table[hash];
            while (current->next != nullptr) { // Last element tak traverse karte hain.
                current = current->next;
            }
            current->next = newEntry; // Last node ke baad naye entry ko link karte hain.
        }

        elementsCount++; // Total elements ka count badhate hain.

        // Agar load factor 0.7 se zyada ho, table resize karte hain.
        if (LoadFactor() > 0.7) {
            int newSize = TABLE_SIZE * 2; // Naya size table ka 2x karte hain.
            ResizeTable(newSize); // Table resize karte hain naye size ke mutabiq.
        }
    }

    // Kisi key ka corresponding value search karte hain.
    int SearchKey(int k) {
        int hash = HashFunc(k); // Key ka hash index calculate karte hain.

        // Linked list traverse karte hain jo us hash index pe hai.
        HashTableEntry* current = table[hash];
        while (current != nullptr) {
            if (current->key == k) { // Agar key mil jaye, uski value return karte hain.
                return current->value;
            }
            current = current->next; // Next node par move karte hain.
        }

        return -1; // Agar key na mile to -1 return karte hain.
    }

    // Hash table se ek key ko remove karte hain.
    void Remove(int k) {
        int hash = HashFunc(k); // Key ka corresponding hash index calculate karte hain.

        HashTableEntry* current = table[hash];
        HashTableEntry* prev = nullptr;

        // Linked list traverse karte hain taake key remove ki ja sake.
        while (current != nullptr && current->key != k) {
            prev = current; // Previous node store karte hain.
            current = current->next; // Current node move karte hain.
        }

        // Agar key mil jaye to us entry ko remove karte hain.
        if (current != nullptr) {
            if (prev != nullptr) {
                prev->next = current->next; // Previous node ko current ke next ke sath link karte hain.
            } else {
                table[hash] = current->next; // Agar first node ho to directly next ko link karte hain.
            }
            delete current; // Memory free karte hain.
            elementsCount--; // Total element count kam karte hain.
        }
    }

    // Hash table ke saare contents ko print karte hain.
    void PrintTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            std::cout << "Index " << i << ": "; // Har index ko print karte hain.
            HashTableEntry* current = table[i];
            while (current != nullptr) {
                // Linked list ke har node ka key aur value print karte hain.
                std::cout << "Key=" << current->key << ", Value=" << current->value << " -> ";
                current = current->next; // Next node par move karte hain.
            }
            std::cout << "Null" << std::endl; // Agar linked list khatam ho to Null print karte hain.
        }
    }

    // Destructor jo dynamically allocated memory ko free kare.
    ~HashMapTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            HashTableEntry* current = table[i];
            while (current != nullptr) {
                HashTableEntry* next = current->next; // Current ka next store karte hain.
                delete current; // Current node ko delete karte hain.
                current = next; // Next node par move karte hain.
            }
            table[i] = nullptr; // Table ke index ko null karte hain.
        }
        delete[] table; // Table array delete karte hain.
    }
};

int main() {
    HashMapTable hashTable;

    // Hash table me values insert karte hain.
    hashTable.Insert(0, 10); // Key=0 aur Value=10 insert kiya.
    hashTable.Insert(10, 20); // Key=10 aur Value=20 insert kiya.
    hashTable.Insert(20, 40); // Key=20 aur Value=40 insert kiya.
    hashTable.Insert(29, 30); // Key=29 aur Value=30 insert kiya.

    // Hash table ko print karte hain.
    std::cout << "Hash Table After Insertions:" << std::endl;
    hashTable.PrintTable();

    // Kisi key ko search karte hain aur uska result display karte hain.
    int value = hashTable.SearchKey(20); // Key=20 ka value dhoondhte hain.
    if (value != -1) {
        std::cout << "Value for searched key is: " << value << std::endl; // Agar value mile to print karte hain.
    } else {
        std::cout << "Key not found." << std::endl; // Agar key na mile to error message print karte hain.
    }
}
