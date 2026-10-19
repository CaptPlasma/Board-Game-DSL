#ifndef VALUE_H
#define VALUE_H

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <variant>
#include <vector>

#include "core/ast/ASTNode.h"

using SourceLocation = ASTNode::SourceLocation;

class Value;
class Object;

using ObjectPtr = std::shared_ptr<Object>;


// A function written in C++ (print, advance, random, ...).
// It is given the evaluated arguments and the location of the call, which it
// should use if it needs to report an error.

using BuiltinFunction = std::function<Value(const std::vector<Value>& args, SourceLocation location)>;
using BuiltinPtr = std::shared_ptr<BuiltinFunction>;


// A Value is anything a variable in the DSL can hold:
//   none, a number, a bool, a string, an object, or a function.

// Create values with the factory functions (Value::number(3)), check what
// you have with type(), and read it with the asXxx() functions. The asXxx()
// functions must only be called when type() says it is that kind of value.

class Value {
public:
    enum class Type { Null, Number, Bool, String, Object, Function, Builtin };

    // A default-constructed Value is "none".
    Value() = default;

    static Value null() { return Value(); }
    static Value number(double n)       { Value v; v.data.emplace<double>(n); return v; }
    static Value boolean(bool b)        { Value v; v.data.emplace<bool>(b); return v; }
    static Value string(std::string s)  { Value v; v.data.emplace<std::string>(std::move(s)); return v; }
    static Value object(ObjectPtr o)    { Value v; v.data.emplace<ObjectPtr>(std::move(o)); return v; }
    // A function written in the DSL. It points into the AST, so the AST must outlive the Value.
    static Value function(const FunctionExprASTNode* f) { Value v; v.data.emplace<const FunctionExprASTNode*>(f); return v; }
    static Value builtin(BuiltinFunction f) {
        Value v;
        v.data.emplace<BuiltinPtr>(std::make_shared<BuiltinFunction>(std::move(f)));
        return v;
    }

    Type type() const;
    std::string typeName() const;   // for error messages, e.g. "number"
    std::string toString() const;   // for print(), e.g. "3" or "True"

    // Numbers, bools and strings compare by value. Objects and functions
    // are equal only if they are the very same object.
    bool equals(const Value& other) const;

    double asNumber() const                { return std::get<double>(data); }
    bool asBool() const                    { return std::get<bool>(data); }
    const std::string& asString() const    { return std::get<std::string>(data); }
    ObjectPtr asObject() const             { return std::get<ObjectPtr>(data); }
    const FunctionExprASTNode* asFunction() const { return std::get<const FunctionExprASTNode*>(data); }
    const BuiltinFunction& asBuiltin() const      { return *std::get<BuiltinPtr>(data); }

private:
    std::variant<std::monostate, double, bool, std::string,
                 ObjectPtr, const FunctionExprASTNode*, BuiltinPtr> data;
};


// A bag of named fields (player.wallet, tile.on_land, settings.title...).
// Some objects are also numbered lists (tiles, players). Items are numbered
// from 1, matching "tile 1 ... tile n" in the language spec.

class Object {
public:
    bool hasField(const std::string& name) const { return fields.count(name) > 0; }

    // precond: hasField(name)
    const Value& getField(const std::string& name) const { return fields.at(name); }

    const std::map<std::string, Value>& getFields() const { return fields; }

    void setField(const std::string& name, const Value& value) {
        // The hook runs first so it can reject a bad value (see Game::createTiles).
        if (onFieldSet) onFieldSet(name, value);
        fields[name] = value;
    }

    size_t itemCount() const { return items.size(); }

    // precond: 1 <= position <= itemCount()
    const Value& getItem(size_t position) const { return items.at(position - 1); }
    void setItem(size_t position, const Value& value) { items.at(position - 1) = value; }

    void addItem(const Value& value) { items.push_back(value); }
    void clearItems() { items.clear(); }

    // Optional hook, called whenever a field is assigned. The game uses it so
    // that "board.num_tiles = 16" can create the tiles.
    std::function<void(const std::string& name, const Value& value)> onFieldSet;

private:
    std::map<std::string, Value> fields;
    std::vector<Value> items;
};

#endif
