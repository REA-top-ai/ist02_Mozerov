#ifndef IDX_LST_INDEX_H
#define IDX_LST_INDEX_H

#include "List.h"

struct SearchResult {
    List* exact;
    List* lower;
    List* upper;
};

class Index {
public:
    Index* left;
    Index* right;

    explicit Index(List* list);
    Index(const char* path, List* list);
    ~Index();

    void add(List* node);
    SearchResult* search(int target);
    void rebalance();
    void serialize(const char* path);

    bool loadOk;

private:
    Index();
    List* item;
    List* root;

    void collect(List* root, List** array, int& n) const;
    void sort(List** array, int n) const;
    void build(List** sorted, int begin, int end);
};

#endif
