#include "core/evaluator/Value.h"

#include <cmath>
#include <sstream>

namespace {

// Whole numbers print without a decimal point (3 not 3.000000).
std::string formatNumber(double n) {
    if (n == std::floor(n) && std::fabs(n) < 1e15) {
        return std::to_string(static_cast<long long>(n));
    }
    std::ostringstream stream;
    stream << n;
    return stream.str();
}

}







Value::Type Value::type() const {
    if (std::holds_alternative<double>(data))       return Type::Number;
    if (std::holds_alternative<bool>(data))         return Type::Bool;
    if (std::holds_alternative<std::string>(data))  return Type::String;
    if (std::holds_alternative<ObjectPtr>(data))    return Type::Object;
    if (std::holds_alternative<const FunctionExprASTNode*>(data))  return Type::Function;
    if (std::holds_alternative<BuiltinPtr>(data))   return Type::Builtin;
    return Type::Null;
}

std::string Value::typeName() const {
    switch (type()) {
        case Type::Null:     return "none";
        case Type::Number:   return "number";
        case Type::Bool:     return "bool";
        case Type::String:   return "string";
        case Type::Object:   return "object";
        case Type::Function: return "function";
        case Type::Builtin:  return "function";
    }
    return "unknown";
}

std::string Value::toString() const {
    switch (type()) {
        case Type::Null:     return "none";
        case Type::Number:   return formatNumber(asNumber());
        case Type::Bool:     return asBool() ? "True" : "False";
        case Type::String:   return asString();
        case Type::Object:   return "<object>";
        case Type::Function: return "<function>";
        case Type::Builtin:  return "<function>";
    }
    return "";
}

bool Value::equals(const Value& other) const {
    if (type() != other.type()) return false;

    switch (type()) {
        case Type::Null:     return true;
        case Type::Number:   return asNumber() == other.asNumber();
        case Type::Bool:     return asBool() == other.asBool();
        case Type::String:   return asString() == other.asString();
        case Type::Object:   return asObject() == other.asObject();
        case Type::Function: return asFunction() == other.asFunction();
        case Type::Builtin:  return &asBuiltin() == &other.asBuiltin();   // the very same builtin
    }
    return false;
}
