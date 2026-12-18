#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace veer {

class JsonValue {
public:
    enum class Type { Null, Bool, Number, String, Array, Object };

    JsonValue() = default;
    static JsonValue makeBool(bool v);
    static JsonValue makeNumber(double v);
    static JsonValue makeString(std::string v);
    static JsonValue makeArray();
    static JsonValue makeObject();

    Type type() const { return type_; }
    bool isObject() const { return type_ == Type::Object; }
    bool isArray() const { return type_ == Type::Array; }
    bool isString() const { return type_ == Type::String; }
    bool isNumber() const { return type_ == Type::Number; }
    bool isBool() const { return type_ == Type::Bool; }

    bool asBool(bool def = false) const { return isBool() ? boolVal_ : def; }
    double asDouble(double def = 0.0) const { return isNumber() ? numVal_ : def; }
    int asInt(int def = 0) const { return isNumber() ? static_cast<int>(numVal_) : def; }
    float asFloat(float def = 0.0f) const { return isNumber() ? static_cast<float>(numVal_) : def; }
    const std::string& asString() const { return strVal_; }
    const std::vector<JsonValue>& asArray() const { return arrVal_; }
    std::vector<JsonValue>& asArrayMut() { return arrVal_; }
    const std::map<std::string, JsonValue>& asObject() const { return objVal_; }
    std::map<std::string, JsonValue>& asObjectMut() { return objVal_; }

    bool has(const std::string& key) const;
    const JsonValue& get(const std::string& key) const;
    void set(const std::string& key, JsonValue val);
    void push(JsonValue val);

    static bool parse(const std::string& text, JsonValue& out, std::string& err);
    static bool parseFile(const std::string& path, JsonValue& out, std::string& err);
    std::string dump(int indent = 0) const;

private:
    Type type_ = Type::Null;
    bool boolVal_ = false;
    double numVal_ = 0.0;
    std::string strVal_;
    std::vector<JsonValue> arrVal_;
    std::map<std::string, JsonValue> objVal_;
};

uint32_t computeCrc32(const std::string& data);

} // namespace veer
