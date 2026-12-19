#include "solution.hpp"
#include "check.hpp"

#include <random>
int main() {
    TextEditor e;
    CHECK(!e.undo() && !e.redo());
    e.addText("code");
    CHECK(e.cursorLeft(2) == "co");
    CHECK(e.deleteText(9) == 2 && e.text() == "de");
    CHECK(e.undo() && e.text() == "code" && e.position() == 2);
    CHECK(e.redo() && e.text() == "de");
    CHECK(e.undo());
    e.addText("XX");
    CHECK(!e.redo() && e.text() == "coXXde");
    CHECK(e.cursorRight(50) == "coXXde");
    CHECK(e.undo() && e.position() == 4);
    CHECK(e.cursorLeft(99).empty());
    CHECK(e.undo() && e.position() == 4);
    TextEditor t;
    t.addText("abcdefghijkl");
    CHECK(t.cursorRight(1) == "cdefghijkl");
    CHECK(t.undo() && t.text().empty());
    CHECK(t.deleteText(5) == 0 && t.redo());

    // Эталон хранит полные версии вместо обратных команд.
    TextEditor editor;
    using State = std::pair<std::string,std::size_t>;
    std::vector<State> states(1);
    std::size_t pos = 0;
    std::mt19937 rng(2296);
    for (int i = 0; i < 2500; ++i) {
        auto [s, c] = states[pos];
        int k = 1 + static_cast<int>(rng() % 9);
        auto count = static_cast<std::size_t>(k);
        auto op = rng() % 6;
        if (op == 4) {
            CHECK(editor.undo() == (pos > 0));
            if (pos) --pos;
        } else if (op == 5) {
            CHECK(editor.redo() == (pos + 1 < states.size()));
            if (pos + 1 < states.size()) ++pos;
        } else {
            if (op == 0) {
                editor.addText("abc");
                s.insert(c,"abc");
                c += 3;
            } else if (op == 1) {
                auto n = std::min(c, count);
                CHECK(editor.deleteText(k) == static_cast<int>(n));
                c -= n;
                s.erase(c,n);
            } else if (op == 2) {
                editor.cursorLeft(k);
                c -= std::min(c,count);
            } else {
                editor.cursorRight(k);
                c = std::min(c+count,s.size());
            }
            if (State(s,c) != states[pos]) {
                states.resize(pos+1);
                states.emplace_back(s,c);
                ++pos;
            }
        }
        CHECK(editor.text() == states[pos].first);
        CHECK(editor.position() == states[pos].second);
    }
}
