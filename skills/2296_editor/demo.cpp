#include "solution.hpp"
#include <iostream>

void show(const TextEditor& editor) {
    auto line = editor.text();
    line.insert(editor.position(), "|");
    std::cout << line << '\n';
}
int main() {
    TextEditor e;
    e.addText("code");
    show(e);
    e.cursorLeft(2);
    show(e);
    e.deleteText(9);
    show(e);
    e.undo();
    show(e);
    e.redo();
    show(e);
}
