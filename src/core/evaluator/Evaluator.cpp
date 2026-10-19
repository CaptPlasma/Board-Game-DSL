#include "core/evaluator/Evaluator.h"

#include <cmath>
#include <cstdlib>
#include <stdexcept>


namespace {

// So a function that calls itself forever shows an error instead of crashing.
const size_t MAX_CALL_DEPTH = 200;

using Operation = BinaryExprASTNode::Operation;

}  // namespace

void fail(const std::string& message, SourceLocation where) {
    if (where.line == 0) throw std::runtime_error(message);
    throw std::runtime_error("line " + std::to_string(where.line) + ", column " +
                             std::to_string(where.column) + ": " + message);
}

Evaluator::Evaluator(Console& console) : console(console) {
    // The spec writes "none" in some examples and "None" in others.
    globals["none"] = Value::null();
    globals["None"] = Value::null();
}

// Public interface

void Evaluator::execute(const ASTNode& node) {
    try {
        node.accept(*this);
    } catch (const BreakSignal&) {
        fail("'break' can only be used inside a loop");
    } catch (const ReturnSignal&) {
        fail("'return' can only be used inside a function");
    } catch (const EndTurnSignal&) {
        fail("endturn() can only be used while the game is running");
    } catch (const WinSignal&) {
        fail("win() can only be used while the game is running");
    }
}

Value Evaluator::call(const Value& function, const std::vector<Value>& args, SourceLocation location) {
    if (function.type() == Value::Type::Builtin) {
        return function.asBuiltin()(args, location);
    }
    if (function.type() != Value::Type::Function) {
        fail("Cannot call a " + function.typeName() + " like a function", location);
    }

    const FunctionExprASTNode* definition = function.asFunction();
    const auto& params = definition->getParams();

    if (args.size() != params.size()) {
        fail("This function takes " + std::to_string(params.size()) +
             " argument(s) but was given " + std::to_string(args.size()), location);
    }
    if (frames.size() >= MAX_CALL_DEPTH) {
        fail("Too many nested function calls. Does a function call itself forever?", location);
    }

    // This call's local variables start out as its parameters.
    std::map<std::string, Value> locals;
    for (size_t i = 0; i < params.size(); i++) {
        // The AST stores parameters as general expressions, but only plain names make sense here.
        const auto* name = dynamic_cast<const VariableExprASTNode*>(params[i].get());
        if (name == nullptr) {
            fail("Function parameters must be plain names", definition->getLocation());
        }
        locals[std::string(name->getName())] = args[i];
    }
    frames.push_back(locals);

    // The frame must be removed however the function ends: return, endturn(), win(), an error...
    Value returned;  // none, unless the function uses return
    try {
        runBlock(definition->getBody());
    } catch (const ReturnSignal& signal) {
        returned = signal.value;
    } catch (const BreakSignal&) {
        frames.pop_back();
        fail("'break' can only be used inside a loop", location);
    } catch (...) {
        frames.pop_back();
        throw;
    }
    frames.pop_back();
    return returned;
}

void Evaluator::defineGlobal(const std::string& name, const Value& value) {
    globals[name] = value;
}

bool Evaluator::hasGlobal(const std::string& name) const {
    return globals.count(name) > 0;
}

Value Evaluator::getGlobal(const std::string& name) const {
    return globals.at(name);
}

const Value* Evaluator::findVariable(const std::string& name) const {
    if (!frames.empty()) {
        auto local = frames.back().find(name);
        if (local != frames.back().end()) return &local->second;
    }

    auto global = globals.find(name);
    if (global != globals.end()) return &global->second;
    return nullptr;
}

// "name = value": updates an existing local or global. A brand new variable is
// local inside a function and global at the top level.
void Evaluator::setVariable(const std::string& name, const Value& value) {
    if (!frames.empty() && frames.back().count(name) > 0) {
        frames.back()[name] = value;
    } else if (globals.count(name) > 0) {
        globals[name] = value;
    } else if (!frames.empty()) {
        frames.back()[name] = value;
    } else {
        globals[name] = value;
    }
}








// Helpers

Value Evaluator::eval(const ASTNode* node) {
    if (node == nullptr) {
        fail("Incomplete expression", SourceLocation());
    }

    result = Value::null();
    node->accept(*this);

    Value value = result;
    result = Value::null();
    return value;
}

void Evaluator::runBlock(const CodeBlockASTNode* block) {
    if (block == nullptr) return;
    block->accept(*this);
}

double Evaluator::toNumber(const Value& value, SourceLocation location) {
    if (value.type() != Value::Type::Number) {
        fail("Expected a number but found a " + value.typeName() +
                           " (" + value.toString() + ")", location);
    }
    return value.asNumber();
}

bool Evaluator::toBool(const Value& value, SourceLocation location) {
    if (value.type() != Value::Type::Bool) {
        fail("Expected True or False but found a " + value.typeName() +
                           " (" + value.toString() + ")", location);
    }
    return value.asBool();
}

ObjectPtr Evaluator::toObject(const Value& value, SourceLocation location) {
    if (value.type() != Value::Type::Object) {
        fail("Expected an object but found a " + value.typeName() +
                           " (" + value.toString() + ")", location);
    }
    return value.asObject();
}

// For "a.b", returns "b". The right side of a '.' is a name, not something to evaluate.
std::string Evaluator::fieldName(const BinaryExprASTNode& access) {
    const auto* name = dynamic_cast<const VariableExprASTNode*>(access.getRight());
    if (name == nullptr) {
        fail("Expected a field name after '.'", access.getLocation());
    }
    return std::string(name->getName());
}

// Converts the value inside "list[...]" to a position, checking that it exists.
size_t Evaluator::checkedIndex(const Object& list, const Value& index, SourceLocation location) {
    double number = toNumber(index, location);
    if (number != std::floor(number)) {
        fail("An index must be a whole number but found " + index.toString(), location);
    }
    if (number < 1 || number > static_cast<double>(list.itemCount())) {
        fail("Index " + index.toString() + " is out of range (valid: 1 to " +
                           std::to_string(list.itemCount()) + ")", location);
    }
    return static_cast<size_t>(number);
}









// Expressions

void Evaluator::visit(const LiteralExprASTNode& node) {
    std::string text(node.getValue());

    switch (node.getLiteralType()) {
        case LiteralExprASTNode::Type::Number:
            result = Value::number(std::strtod(text.c_str(), nullptr));
            break;
        case LiteralExprASTNode::Type::Boolean:
            result = Value::boolean(text == "True");
            break;
        case LiteralExprASTNode::Type::String:
            result = Value::string(text);
            break;
        case LiteralExprASTNode::Type::None:
            result = Value::null();
            break;
    }
}

void Evaluator::visit(const VariableExprASTNode& node) {
    std::string name(node.getName());

    const Value* value = findVariable(name);
    if (value == nullptr) {
        fail("Unknown variable '" + name + "'", node.getLocation());
    }
    result = *value;
}

void Evaluator::visit(const UnaryExprASTNode& node) {
    Value child = eval(node.getChild());

    switch (node.getOperation()) {
        case UnaryExprASTNode::Operation::Not:
            result = Value::boolean(!toBool(child, node.getLocation()));
            break;
        case UnaryExprASTNode::Operation::Neg:
            result = Value::number(-toNumber(child, node.getLocation()));
            break;
        case UnaryExprASTNode::Operation::Pos:
            result = Value::number(toNumber(child, node.getLocation()));
            break;
    }
}

void Evaluator::visit(const BinaryExprASTNode& node) {
    Value value;

    switch (node.getOperation()) {
        case Operation::Assign:
            evalAssign(node);  // sets result itself
            return;
        case Operation::And:
        case Operation::Or:
            value = evalLogical(node);
            break;
        case Operation::Field:
            value = evalField(node);
            break;
        case Operation::Index:
            value = evalIndex(node);
            break;
        default: {
            Value left = eval(node.getLeft());
            Value right = eval(node.getRight());
            value = applyOperator(node.getOperation(), left, right, node.getLocation());
            break;
        }
    }

    result = value;
}

// + - * / % == != < > <= >=
Value Evaluator::applyOperator(Operation operation, const Value& left, const Value& right,
                               SourceLocation location) {
    switch (operation) {
        case Operation::Add:
            // If either side is a string, glue them together: "Rolled " + 4 is "Rolled 4".
            if (left.type() == Value::Type::String || right.type() == Value::Type::String) {
                return Value::string(left.toString() + right.toString());
            }
            return Value::number(toNumber(left, location) + toNumber(right, location));

        case Operation::EQ:
            return Value::boolean(left.equals(right));
        case Operation::DNE:
            return Value::boolean(!left.equals(right));

        default:
            break;
    }

    // Everything left needs two numbers.
    double a = toNumber(left, location);
    double b = toNumber(right, location);

    switch (operation) {
        case Operation::Sub: return Value::number(a - b);
        case Operation::Mul: return Value::number(a * b);
        case Operation::Div:
            if (b == 0) fail("Cannot divide by zero", location);
            return Value::number(a / b);
        case Operation::Mod:
            if (b == 0) fail("Cannot take a remainder by zero", location);
            return Value::number(std::fmod(a, b));
        case Operation::GT:  return Value::boolean(a > b);
        case Operation::LT:  return Value::boolean(a < b);
        case Operation::GTE: return Value::boolean(a >= b);
        case Operation::LTE: return Value::boolean(a <= b);
        default:
            fail("This operator is not supported", location);
    }
}

// && and || only evaluate the right side if they have to (short-circuit),
// so "x != none && x.size > 3" is safe.
Value Evaluator::evalLogical(const BinaryExprASTNode& node) {
    bool left = toBool(eval(node.getLeft()), node.getLocation());

    if (node.getOperation() == Operation::And && !left) return Value::boolean(false);
    if (node.getOperation() == Operation::Or && left) return Value::boolean(true);

    return Value::boolean(toBool(eval(node.getRight()), node.getLocation()));
}

// object.name
Value Evaluator::evalField(const BinaryExprASTNode& node) {
    ObjectPtr object = toObject(eval(node.getLeft()), node.getLocation());
    std::string name = fieldName(node);

    if (!object->hasField(name)) {
        fail("This object has no field called '" + name + "'", node.getLocation());
    }
    return object->getField(name);
}

// list[position]
Value Evaluator::evalIndex(const BinaryExprASTNode& node) {
    ObjectPtr list = toObject(eval(node.getLeft()), node.getLocation());
    Value index = eval(node.getRight());

    return list->getItem(checkedIndex(*list, index, node.getLocation()));
}

void Evaluator::visit(const ArrayExprASTNode& node) {
    ObjectPtr array = std::make_shared<Object>();
    for (const auto& member : node.getMembers()) {
        array->addItem(eval(member.get()));
    }

    result = Value::object(array);
}




// Assignment: "target = value"
// The target can be a variable, an object field, or a list position.

void Evaluator::evalAssign(const BinaryExprASTNode& node) {
    Value value = eval(node.getRight());
    const ExprASTNode* target = node.getLeft();

    if (const auto* variable = dynamic_cast<const VariableExprASTNode*>(target)) {
        setVariable(std::string(variable->getName()), value);

    } else if (const auto* access = dynamic_cast<const BinaryExprASTNode*>(target)) {
        if (access->getOperation() == Operation::Field) {
            assignField(*access, value);
        } else if (access->getOperation() == Operation::Index) {
            assignIndex(*access, value);
        } else {
            fail("Cannot assign to this expression", node.getLocation());
        }

    } else {
        fail("Cannot assign to this expression", node.getLocation());
    }

    result = value;  // an assignment is also an expression whose value is the assigned value
}

void Evaluator::assignField(const BinaryExprASTNode& access, const Value& value) {
    ObjectPtr object = toObject(eval(access.getLeft()), access.getLocation());

    object->setField(fieldName(access), value);
}

void Evaluator::assignIndex(const BinaryExprASTNode& access, const Value& value) {
    ObjectPtr list = toObject(eval(access.getLeft()), access.getLocation());
    Value index = eval(access.getRight());

    list->setItem(checkedIndex(*list, index, access.getLocation()), value);
}







// Functions

// Evaluating "func(...): ..." just creates a function value. Nothing runs yet.
void Evaluator::visit(const FunctionExprASTNode& node) {
    result = Value::function(&node);
}

void Evaluator::visit(const CallExprASTNode& node) {
    Value function = eval(node.getFn());

    std::vector<Value> args;
    for (const auto& param : node.getParams()) {
        args.push_back(eval(param.get()));
    }

    result = call(function, args, node.getLocation());
}

void Evaluator::visit(const ReturnASTNode& node) {
    Value value = node.getValue() ? eval(node.getValue()) : Value::null();
    throw ReturnSignal{value};
}










// Statements

void Evaluator::visit(const CodeBlockASTNode& node) {
    for (const auto& statement : node.getBody()) {
        statement->accept(*this);
    }
}

void Evaluator::visit(const ProgramASTNode& node) {
    for (const auto& statement : node.getBody()) {
        statement->accept(*this);
    }
}

void Evaluator::visit(const ConditionalASTNode& node) {
    Value condition = eval(node.getCondition());

    if (toBool(condition, node.getLocation())) {
        runBlock(node.getBody());
    } else {
        runBlock(node.getAlternative());  // nullptr when there is no "else"
    }
}

void Evaluator::visit(const LoopASTNode& node) {
    while (toBool(eval(node.getCondition()), node.getLocation())) {
        try {
            runBlock(node.getBody());
        } catch (const BreakSignal&) {
            break;
        }
    }
}

// foreach item in list: sets item to each element in order and runs the body.
void Evaluator::visit(const ForEachASTNode& node) {
    ObjectPtr list = toObject(eval(node.getIterable()), node.getLocation());
    std::string name(node.getVariable()->getName());

    for (size_t position = 1; position <= list->itemCount(); position++) {
        setVariable(name, list->getItem(position));
        try {
            runBlock(node.getBody());
        } catch (const BreakSignal&) {
            break;
        }
    }
}

void Evaluator::visit(const BreakASTNode&) {
    throw BreakSignal{};
}

// Shows a menu to the player and runs the body of the option they pick.
// (The node's target says which player is asked.
// Right now just a simple text output, so it can be ignored.
void Evaluator::visit(const OptionASTNode& node) {
    std::vector<std::string> labels;
    for (const auto& option : node.getOptions()) {
        labels.push_back(std::string(option->getValue()));
    }
    if (labels.empty()) {
        fail("A list of options needs at least one choice", node.getLocation());
    }

    std::string prompt = "Choose an option:";
    if (node.getPrompt() != nullptr) {
        prompt = std::string(node.getPrompt()->getValue());
    }

    size_t chosen = console.askChoice(prompt, labels);

    if (chosen < node.getBodies().size()) {
        runBlock(node.getBodies()[chosen].get());
    }
}
