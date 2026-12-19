#pragma once
#include <cctype>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class Environment {
    const Environment* outer;
    std::unordered_map<std::string,int> bindings;
public:
    explicit Environment(const Environment* parent = nullptr) : outer(parent) {}
    void define(const std::string& name, int value) { bindings[name] = value; }
    int lookup(const std::string& name) const {
        for (auto scope = this; scope; scope = scope->outer) {
            auto found = scope->bindings.find(name);
            if (found != scope->bindings.end()) return found->second;
        }
        throw std::invalid_argument("Unknown variable: " + name);
    }
};

class Expression {
public:
    virtual ~Expression() = default;
    virtual int evaluate(const Environment& env) const = 0;
};
using Expr = std::unique_ptr<Expression>;

class NumberExpression final : public Expression {
    int value;
public:
    explicit NumberExpression(int x) : value(x) {}
    int evaluate(const Environment&) const override { return value; }
};

class VariableExpression final : public Expression {
    std::string name;
public:
    explicit VariableExpression(std::string id) : name(std::move(id)) {}
    int evaluate(const Environment& env) const override { return env.lookup(name); }
};

class BinaryExpression : public Expression {
    Expr left, right;
    virtual long long combine(long long a, long long b) const = 0;
public:
    BinaryExpression(Expr a, Expr b) : left(std::move(a)), right(std::move(b)) {}
    int evaluate(const Environment& env) const final {
        int a = left->evaluate(env);
        int b = right->evaluate(env);
        long long result = combine(a,b);
        if (result > std::numeric_limits<int>::max() || result < std::numeric_limits<int>::min())
            throw std::overflow_error("Integer overflow");
        return static_cast<int>(result);
    }
};

class AddExpression final : public BinaryExpression {
public:
    using BinaryExpression::BinaryExpression;
    long long combine(long long a, long long b) const override { return a + b; }
};

class MultiplyExpression final : public BinaryExpression {
public:
    using BinaryExpression::BinaryExpression;
    long long combine(long long a, long long b) const override { return a * b; }
};

class LetExpression final : public Expression {
    std::vector<std::pair<std::string,Expr>> bindings;
    Expr body;
public:
    LetExpression(std::vector<std::pair<std::string,Expr>> defs, Expr result)
        : bindings(std::move(defs)), body(std::move(result)) {}
    int evaluate(const Environment& env) const override {
        Environment local(&env);
        for (const auto& binding : bindings)
            local.define(binding.first, binding.second->evaluate(local));
        return body->evaluate(local);
    }
};

class Tokenizer {
public:
    static std::vector<std::string> split(const std::string& input) {
        std::vector<std::string> result;
        std::string word;
        auto flush = [&]() {
            if (!word.empty()) {
                result.push_back(word);
                word.clear();
            }
        };
        for (char c : input) {
            if (c == '(' || c == ')') {
                flush();
                result.emplace_back(1,c);
            } else if (std::isspace(static_cast<unsigned char>(c))) flush();
            else word.push_back(c);
        }
        flush();
        return result;
    }
};

class Parser {
    std::vector<std::string> tokens;
    std::size_t pos = 0;
    std::string take() {
        if (pos == tokens.size()) throw std::invalid_argument("Unexpected end");
        return tokens[pos++];
    }
    void close() {
        if (take() != ")") throw std::invalid_argument("Expected closing parenthesis");
    }
    static bool isName(const std::string& s) {
        if (s.empty() || s[0] < 'a' || s[0] > 'z') return false;
        if (s == "add" || s == "mult" || s == "let") return false;
        for (char c : s)
            if (!(c >= 'a' && c <= 'z') && !(c >= '0' && c <= '9')) return false;
        return true;
    }
    Expr parseLet() {
        std::vector<std::pair<std::string,Expr>> defs;
        // Имя перед ')' является результатом, а не новым присваиванием.
        while (pos + 1 < tokens.size() && isName(tokens[pos]) && tokens[pos+1] != ")") {
            auto name = take();
            auto value = expression();
            defs.emplace_back(std::move(name), std::move(value));
        }
        if (defs.empty()) throw std::invalid_argument("Expected a binding");
        auto result = expression();
        close();
        return std::make_unique<LetExpression>(std::move(defs), std::move(result));
    }
    Expr expression() {
        auto word = take();
        if (word != "(") {
            if (isName(word)) return std::make_unique<VariableExpression>(word);
            std::size_t used = 0;
            int value = std::stoi(word, &used);
            if (used != word.size() || word.front() == '+')
                throw std::invalid_argument("Invalid number");
            return std::make_unique<NumberExpression>(value);
        }
        auto op = take();
        if (op == "let") return parseLet();
        if (op != "add" && op != "mult") throw std::invalid_argument("Unknown operator");
        auto a = expression();
        auto b = expression();
        close();
        if (op == "add") return std::make_unique<AddExpression>(std::move(a),std::move(b));
        return std::make_unique<MultiplyExpression>(std::move(a),std::move(b));
    }
public:
    explicit Parser(const std::string& input) : tokens(Tokenizer::split(input)) {}
    Expr parse() {
        auto tree = expression();
        if (pos != tokens.size()) throw std::invalid_argument("Trailing tokens");
        return tree;
    }
};

class Interpreter {
public:
    int evaluate(const std::string& input) const {
        auto root = Parser(input).parse();
        return root->evaluate(Environment{});
    }
};

class Solution {
public:
    int evaluate(std::string expression) { return Interpreter{}.evaluate(expression); }
};
