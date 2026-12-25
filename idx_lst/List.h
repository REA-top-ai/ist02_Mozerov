#ifndef IDX_LST_LIST_H
#define IDX_LST_LIST_H

class List {
public:
    List();
    explicit List(const char* path);
    ~List();

    List* head;
    List* tail;
    List* next;
    List* previous;

    void add(int value);
    void remove(List* node);
    int size();
    void serialize(const char* path);

    int value;
    bool loadOk;

private:
    List* owner;
    int count;

    List(List* root, int value);
    friend class Index;
};

#endif
