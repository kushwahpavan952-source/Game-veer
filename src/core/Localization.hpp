#pragma once

#include <map>
#include <string>

namespace veer {

enum class Language { Hindi, English };

class Localization {
public:
    bool loadFromJsonStrings(const std::string& hiJson, const std::string& enJson, std::string& err);
    bool loadFromFiles(const std::string& hiPath, const std::string& enPath, std::string& err);

    void setLanguage(Language lang) { lang_ = lang; }
    Language language() const { return lang_; }
    void toggleLanguage() { lang_ = (lang_ == Language::Hindi) ? Language::English : Language::Hindi; }

    std::string tr(const std::string& key) const;

private:
    Language lang_ = Language::Hindi;
    std::map<std::string, std::string> hi_;
    std::map<std::string, std::string> en_;
};

} // namespace veer
