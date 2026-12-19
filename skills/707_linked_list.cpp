#include <memory>
#include <utility>

class MyLinkedList {
    struct Node {
        int value;
        std::unique_ptr<Node> next;
        explicit Node(int x) : value(x) {}
    };
    std::unique_ptr<Node> head;

    // Возвращаем адрес владельца узла. В конце списка владелец пуст.
    std::unique_ptr<Node>* linkAt(int index) {
        if (index < 0) return nullptr;
        auto* link = &head;
        for (int i = 0; i < index; ++i) {
            if (!*link) return nullptr;
            link = &(*link)->next;
        }
        return link;
    }

    static void insert(std::unique_ptr<Node>& link, int val) {
        auto node = std::make_unique<Node>(val);
        node->next = std::move(link);
        link = std::move(node);
    }

public:
    int get(int index) const {
        const Node* p = head.get();
        if (index < 0) return -1;
        for (int i = 0; p && i < index; ++i) p = p->next.get();
        return p ? p->value : -1;
    }

    void addAtHead(int val) { insert(head, val); }

    void addAtTail(int val) {
        auto* link = &head;
        while (*link) link = &(*link)->next;
        insert(*link, val);
    }

    void addAtIndex(int index, int val) {
        if (auto* link = linkAt(index)) insert(*link, val);
    }

    void deleteAtIndex(int index) {
        auto* link = linkAt(index);
        if (!link || !*link) return;
        auto removed = std::move(*link);
        *link = std::move(removed->next);
    }
};

#ifdef LOCAL_TESTS
#include "../tests/check.hpp"
int main() {
    MyLinkedList list;
    CHECK(list.get(0) == -1);
    list.addAtHead(1);
    list.addAtTail(3);
    list.addAtIndex(1, 2);
    CHECK(list.get(0) == 1 && list.get(1) == 2 && list.get(2) == 3);
    list.deleteAtIndex(1);
    CHECK(list.get(1) == 3);
    list.addAtIndex(3, 8);
    list.deleteAtIndex(4);
    CHECK(list.get(2) == -1);
    list.addAtIndex(2, 4);
    CHECK(list.get(2) == 4);
    list.deleteAtIndex(0);
    CHECK(list.get(0) == 3);
    list.deleteAtIndex(1);
    list.deleteAtIndex(0);
    CHECK(list.get(0) == -1);
}
#endif
