#include "core/JsonValue.hpp"

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace veer {

namespace {
const JsonValue kNullValue{};

class Parser {
public:
    explicit Parser(const std::string& s) : s_(s) {}

    bool parseRoot(JsonValue& out, std::string& err) {
        skipWs();
        if (!parseValue(out, err)) return false;
        skipWs();
        if (pos_ != s_.size()) {
            err = "Trailing characters after JSON root";
            return false;
        }
        return true;
    }

private:
    void skipWs() {
        while (pos_ < s_.size() && std::isspace(static_cast<unsigned char>(s_[pos_]))) {
            ++pos_;
        }
    }

    bool parseValue(JsonValue& out, std::string& err) {
        skipWs();
        if (pos_ >= s_.size()) {
            err = "Unexpected end of JSON";
            return false;
        }
        char c = s_[pos_];
        if (c == '{') return parseObject(out, err);
        if (c == '[') return parseArray(out, err);
        if (c == '"') {
            std::string str;
            if (!parseString(str, err)) return false;
            out = JsonValue::makeString(std::move(str));
            return true;
        }
        if (c == 't' && s_.compare(pos_, 4, "true") == 0) {
            pos_ += 4;
            out = JsonValue::makeBool(true);
            return true;
        }
        if (c == 'f' && s_.compare(pos_, 5, "false") == 0) {
            pos_ += 5;
            out = JsonValue::makeBool(false);
            return true;
        }
        if (c == 'n' && s_.compare(pos_, 4, "null") == 0) {
            pos_ += 4;
            out = JsonValue();
            return true;
        }
        if (c == '-' || std::isdigit(static_cast<unsigned char>(c))) {
            return parseNumber(out, err);
        }
        err = std::string("Unexpected JSON character: ") + c;
        return false;
    }

    bool parseString(std::string& out, std::string& err) {
        if (s_[pos_] != '"') {
            err = "Expected '\"'";
            return false;
        }
        ++pos_;
        out.clear();
        while (pos_ < s_.size()) {
            char c = s_[pos_++];
            if (c == '"') return true;
            if (c == '\\') {
                if (pos_ >= s_.size()) {
                    err = "Unterminated escape sequence";
                    return false;
                }
                char e = s_[pos_++];
                switch (e) {
                    case '"': out.push_back('"'); break;
                    case '\\': out.push_back('\\'); break;
                    case '/': out.push_back('/'); break;
                    case 'n': out.push_back('\n'); break;
                    case 'r': out.push_back('\r'); break;
                    case 't': out.push_back('\t'); break;
                    default: out.push_back(e); break;
                }
            } else {
                out.push_back(c);
            }
        }
        err = "Unterminated JSON string";
        return false;
    }

    bool parseNumber(JsonValue& out, std::string& err) {
        size_t start = pos_;
        if (s_[pos_] == '-') ++pos_;
        while (pos_ < s_.size() && std::isdigit(static_cast<unsigned char>(s_[pos_]))) ++pos_;
        if (pos_ < s_.size() && s_[pos_] == '.') {
            ++pos_;
            while (pos_ < s_.size() && std::isdigit(static_cast<unsigned char>(s_[pos_]))) ++pos_;
        }
        if (pos_ < s_.size() && (s_[pos_] == 'e' || s_[pos_] == 'E')) {
            ++pos_;
            if (pos_ < s_.size() && (s_[pos_] == '+' || s_[pos_] == '-')) ++pos_;
            while (pos_ < s_.size() && std::isdigit(static_cast<unsigned char>(s_[pos_]))) ++pos_;
        }
        std::string sub = s_.substr(start, pos_ - start);
        char* endPtr = nullptr;
        double val = std::strtod(sub.c_str(), &endPtr);
        if (!endPtr || *endPtr != '\0') {
            err = "Invalid JSON number: " + sub;
            return false;
        }
        out = JsonValue::makeNumber(val);
        return true;
    }

    bool parseArray(JsonValue& out, std::string& err) {
        ++pos_; // skip '['
        out = JsonValue::makeArray();
        skipWs();
        if (pos_ < s_.size() && s_[pos_] == ']') {
            ++pos_;
            return true;
        }
        while (pos_ < s_.size()) {
            JsonValue elem;
            if (!parseValue(elem, err)) return false;
            out.push(std::move(elem));
            skipWs();
            if (pos_ < s_.size() && s_[pos_] == ',') {
                ++pos_;
                continue;
            }
            if (pos_ < s_.size() && s_[pos_] == ']') {
                ++pos_;
                return true;
            }
            err = "Expected ',' or ']' in JSON array";
            return false;
        }
        err = "Unterminated JSON array";
        return false;
    }

    bool parseObject(JsonValue& out, std::string& err) {
        ++pos_; // skip '{'
        out = JsonValue::makeObject();
        skipWs();
        if (pos_ < s_.size() && s_[pos_] == '}') {
            ++pos_;
            return true;
        }
        while (pos_ < s_.size()) {
            skipWs();
            std::string key;
            if (!parseString(key, err)) return false;
            skipWs();
            if (pos_ >= s_.size() || s_[pos_] != ':') {
                err = "Expected ':' after JSON key";
                return false;
            }
            ++pos_;
            JsonValue val;
            if (!parseValue(val, err)) return false;
            out.set(key, std::move(val));
            skipWs();
            if (pos_ < s_.size() && s_[pos_] == ',') {
                ++pos_;
                continue;
            }
            if (pos_ < s_.size() && s_[pos_] == '}') {
                ++pos_;
                return true;
            }
            err = "Expected ',' or '}' in JSON object";
            return false;
        }
        err = "Unterminated JSON object";
        return false;
    }

    const std::string& s_;
    size_t pos_ = 0;
};

std::string escapeStr(const std::string& s) {
    std::string out = "\"";
    for (char c : s) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default: out.push_back(c); break;
        }
    }
    out.push_back('"');
    return out;
}
} // namespace

JsonValue JsonValue::makeBool(bool v) {
    JsonValue j;
    j.type_ = Type::Bool;
    j.boolVal_ = v;
    return j;
}

JsonValue JsonValue::makeNumber(double v) {
    JsonValue j;
    j.type_ = Type::Number;
    j.numVal_ = v;
    return j;
}

JsonValue JsonValue::makeString(std::string v) {
    JsonValue j;
    j.type_ = Type::String;
    j.strVal_ = std::move(v);
    return j;
}

JsonValue JsonValue::makeArray() {
    JsonValue j;
    j.type_ = Type::Array;
    return j;
}

JsonValue JsonValue::makeObject() {
    JsonValue j;
    j.type_ = Type::Object;
    return j;
}

bool JsonValue::has(const std::string& key) const {
    return isObject() && objVal_.find(key) != objVal_.end();
}

const JsonValue& JsonValue::get(const std::string& key) const {
    if (!isObject()) return kNullValue;
    auto it = objVal_.find(key);
    return it != objVal_.end() ? it->second : kNullValue;
}

void JsonValue::set(const std::string& key, JsonValue val) {
    type_ = Type::Object;
    objVal_[key] = std::move(val);
}

void JsonValue::push(JsonValue val) {
    type_ = Type::Array;
    arrVal_.push_back(std::move(val));
}

bool JsonValue::parse(const std::string& text, JsonValue& out, std::string& err) {
    Parser p(text);
    return p.parseRoot(out, err);
}

bool JsonValue::parseFile(const std::string& path, JsonValue& out, std::string& err) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) {
        err = "Failed to open file: " + path;
        return false;
    }
    std::ostringstream ss;
    ss << in.rdbuf();
    return parse(ss.str(), out, err);
}

std::string JsonValue::dump(int indent) const {
    switch (type_) {
        case Type::Null: return "null";
        case Type::Bool: return boolVal_ ? "true" : "false";
        case Type::Number: {
            std::ostringstream ss;
            if (std::floor(numVal_) == numVal_ && std::fabs(numVal_) < 1e12) {
                ss << static_cast<long long>(numVal_);
            } else {
                ss << std::fixed << std::setprecision(2) << numVal_;
            }
            return ss.str();
        }
        case Type::String: return escapeStr(strVal_);
        case Type::Array: {
            std::string out = "[";
            for (size_t i = 0; i < arrVal_.size(); ++i) {
                if (i > 0) out += ",";
                out += arrVal_[i].dump(indent);
            }
            out += "]";
            return out;
        }
        case Type::Object: {
            std::string out = "{";
            bool first = true;
            for (const auto& kv : objVal_) {
                if (!first) out += ",";
                first = false;
                out += escapeStr(kv.first) + ":" + kv.second.dump(indent);
            }
            out += "}";
            return out;
        }
    }
    return "null";
}

uint32_t computeCrc32(const std::string& data) {
    uint32_t crc = 0xFFFFFFFFu;
    for (unsigned char b : data) {
        crc ^= b;
        for (int i = 0; i < 8; ++i) {
            crc = (crc & 1u) ? (crc >> 1) ^ 0xEDB88320u : (crc >> 1);
        }
    }
    return ~crc;
}

} // namespace veer
