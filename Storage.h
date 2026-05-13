#ifndef STORAGE_H
#define STORAGE_H

template <typename T>
class Storage {
private:
    T data[100];
    int count;
public:
    Storage() : count(0) {
        for (int i = 0; i < 100; ++i) {
            data[i] = nullptr;
        }
    }

    ~Storage() {
        // Since T is expected to be a pointer type, we delete the dynamically allocated objects.
        for (int i = 0; i < count; ++i) {
            if (data[i] != nullptr) {
                delete data[i];
                data[i] = nullptr;
            }
        }
    }

    void add(T item) {
        if (count < 100) {
            data[count++] = item;
        }
    }

    void removeById(int id) {
        int indexToRemove = -1;
        for (int i = 0; i < count; ++i) {
            if (data[i] != nullptr && data[i]->getId() == id) {
                indexToRemove = i;
                break;
            }
        }

        if (indexToRemove != -1) {
            delete data[indexToRemove]; // Free memory
            // Shift elements to the left
            for (int i = indexToRemove; i < count - 1; ++i) {
                data[i] = data[i + 1];
            }
            data[count - 1] = nullptr;
            count--;
        }
    }

    T findById(int id) const {
        for (int i = 0; i < count; ++i) {
            if (data[i] != nullptr && data[i]->getId() == id) {
                return data[i];
            }
        }
        return nullptr;
    }

    T* getAll() {
        return data;
    }

    int size() const {
        return count;
    }
};

#endif
