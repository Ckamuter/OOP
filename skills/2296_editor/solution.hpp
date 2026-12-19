#pragma once
#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

// Курсор расположен между left и right. Ближайший символ справа лежит в конце right.
class TextBuffer {
    std::string left, right;
public:
    void insert(const std::string& text) { left += text; }
    std::string erase(int count) {
        if (count <= 0) return {};
        auto length = std::min(left.size(), static_cast<std::size_t>(count));
        std::string removed = left.substr(left.size() - length);
        left.resize(left.size() - length);
        return removed;
    }
    int moveLeft(int count) {
        int moved = 0;
        while (moved < count && !left.empty()) {
            right.push_back(left.back());
            left.pop_back();
            ++moved;
        }
        return moved;
    }
    int moveRight(int count) {
        int moved = 0;
        while (moved < count && !right.empty()) {
            left.push_back(right.back());
            right.pop_back();
            ++moved;
        }
        return moved;
    }
    std::string preview() const { return left.substr(left.size() > 10 ? left.size() - 10 : 0); }
    std::string text() const { return left + std::string(right.rbegin(), right.rend()); }
    std::size_t position() const { return left.size(); }
};

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual int execute(TextBuffer& buffer) = 0;
    virtual void undo(TextBuffer& buffer) const = 0;
};

class InsertCommand final : public ICommand {
    std::string text;
public:
    explicit InsertCommand(std::string value) : text(std::move(value)) {}
    int execute(TextBuffer& b) override {
        b.insert(text);
        return static_cast<int>(text.size());
    }
    void undo(TextBuffer& b) const override { b.erase(static_cast<int>(text.size())); }
};

class DeleteCommand final : public ICommand {
    int requested;
    std::string removed;
public:
    explicit DeleteCommand(int k) : requested(k) {}
    int execute(TextBuffer& b) override {
        removed = b.erase(requested);
        return static_cast<int>(removed.size());
    }
    void undo(TextBuffer& b) const override { b.insert(removed); }
};

class MoveLeftCommand final : public ICommand {
    int requested, moved = 0;
public:
    explicit MoveLeftCommand(int k) : requested(k) {}
    int execute(TextBuffer& b) override { return moved = b.moveLeft(requested); }
    void undo(TextBuffer& b) const override { b.moveRight(moved); }
};

class MoveRightCommand final : public ICommand {
    int requested, moved = 0;
public:
    explicit MoveRightCommand(int k) : requested(k) {}
    int execute(TextBuffer& b) override { return moved = b.moveRight(requested); }
    void undo(TextBuffer& b) const override { b.moveLeft(moved); }
};

class CommandHistory {
    std::vector<std::unique_ptr<ICommand>> past, future;
public:
    int apply(TextBuffer& buffer, std::unique_ptr<ICommand> cmd) {
        int changed = cmd->execute(buffer);
        if (changed > 0) {
            past.push_back(std::move(cmd));
            future.clear();
        }
        return changed;
    }
    bool undo(TextBuffer& buffer) {
        if (past.empty()) return false;
        past.back()->undo(buffer);
        future.push_back(std::move(past.back()));
        past.pop_back();
        return true;
    }
    bool redo(TextBuffer& buffer) {
        if (future.empty()) return false;
        future.back()->execute(buffer);
        past.push_back(std::move(future.back()));
        future.pop_back();
        return true;
    }
};

class TextEditor {
    TextBuffer buffer;
    CommandHistory history;
public:
    void addText(std::string text) {
        history.apply(buffer, std::make_unique<InsertCommand>(std::move(text)));
    }
    int deleteText(int k) {
        return history.apply(buffer, std::make_unique<DeleteCommand>(k));
    }
    std::string cursorLeft(int k) {
        history.apply(buffer, std::make_unique<MoveLeftCommand>(k));
        return buffer.preview();
    }
    std::string cursorRight(int k) {
        history.apply(buffer, std::make_unique<MoveRightCommand>(k));
        return buffer.preview();
    }
    bool undo() { return history.undo(buffer); }
    bool redo() { return history.redo(buffer); }
    std::string text() const { return buffer.text(); }
    std::size_t position() const { return buffer.position(); }
};
