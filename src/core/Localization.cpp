#include "core/Localization.hpp"
#include "core/JsonValue.hpp"

namespace veer {

namespace {
bool extractMap(const JsonValue& root, std::map<std::string, std::string>& dest) {
    if (!root.isObject()) return false;
    dest.clear();
    for (const auto& kv : root.asObject()) {
        if (kv.second.isString()) {
            dest[kv.first] = kv.second.asString();
        }
    }
    return !dest.empty();
}
} // namespace

bool Localization::loadFromJsonStrings(const std::string& hiJson, const std::string& enJson, std::string& err) {
    JsonValue hiRoot, enRoot;
    if (!JsonValue::parse(hiJson, hiRoot, err)) return false;
    if (!JsonValue::parse(enJson, enRoot, err)) return false;
    return extractMap(hiRoot, hi_) && extractMap(enRoot, en_);
}

bool Localization::loadFromFiles(const std::string& hiPath, const std::string& enPath, std::string& err) {
    JsonValue hiRoot, enRoot;
    if (!JsonValue::parseFile(hiPath, hiRoot, err)) return false;
    if (!JsonValue::parseFile(enPath, enRoot, err)) return false;
    return extractMap(hiRoot, hi_) && extractMap(enRoot, en_);
}

std::string Localization::tr(const std::string& key) const {
    const auto& table = (lang_ == Language::Hindi) ? hi_ : en_;
    auto it = table.find(key);
    if (it != table.end()) return it->second;
    auto fallback = en_.find(key);
    if (fallback != en_.end()) return fallback->second;
    return key;
}

} // namespace veer
