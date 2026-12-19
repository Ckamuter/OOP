#pragma once
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

class NestedElement;
using Node = std::shared_ptr<const NestedElement>;
using Children = std::vector<Node>;

class NestedElement {
public:
    virtual ~NestedElement() = default;
    virtual void appendTo(std::vector<int>& out) const = 0;
    virtual const Children* children() const { return nullptr; }
    virtual int integer() const { throw std::logic_error("Not an integer"); }
};

class IntegerElement final : public NestedElement {
    int value;
public:
    explicit IntegerElement(int x) : value(x) {}
    int integer() const override { return value; }
    void appendTo(std::vector<int>& out) const override { out.push_back(value); }
};

class ListElement final : public NestedElement {
    Children items;
public:
    explicit ListElement(Children values) : items(std::move(values)) {
        for (const auto& p : items)
            if (!p) throw std::invalid_argument("Null child");
    }
    const Children* children() const override { return &items; }
    void appendTo(std::vector<int>& out) const override {
        for (const auto& item : items) item->appendTo(out);
    }
};

inline Node number(int x) { return std::make_shared<IntegerElement>(x); }
inline Node group(Children xs) { return std::make_shared<ListElement>(std::move(xs)); }

class IIterator {
public:
    virtual ~IIterator() = default;
    virtual bool hasNext() = 0;
    virtual int next() = 0;
};

class EagerIterator final : public IIterator {
    std::vector<int> values;
    std::size_t position = 0;
public:
    explicit EagerIterator(const Node& root) {
        if (!root) throw std::invalid_argument("Missing root");
        root->appendTo(values);
    }
    bool hasNext() override { return position < values.size(); }
    int next() override {
        if (!hasNext()) throw std::out_of_range("End of sequence");
        return values[position++];
    }
};

class LazyIterator final : public IIterator {
    struct Frame { Node node; std::size_t offset; };
    std::vector<Frame> stack;
public:
    explicit LazyIterator(Node root) {
        if (!root) throw std::invalid_argument("Missing root");
        stack.push_back({std::move(root), 0});
    }
    bool hasNext() override {
        while (!stack.empty()) {
            auto& current = stack.back();
            auto children = current.node->children();
            if (!children) return true;
            if (current.offset == children->size()) {
                stack.pop_back();
            } else {
                Node child = (*children)[current.offset++];
                stack.push_back({std::move(child), 0});
            }
        }
        return false;
    }
    int next() override {
        if (!hasNext()) throw std::out_of_range("End of sequence");
        int x = stack.back().node->integer();
        stack.pop_back();
        return x;
    }
};

class NestedCollection {
    Node root;
public:
    explicit NestedCollection(Children values) : root(group(std::move(values))) {}
    std::unique_ptr<IIterator> lazy() const { return std::make_unique<LazyIterator>(root); }
    std::unique_ptr<IIterator> eager() const { return std::make_unique<EagerIterator>(root); }
};
