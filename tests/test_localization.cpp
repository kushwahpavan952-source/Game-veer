#include "core/Localization.hpp"
#include <cassert>
#include <iostream>

int main() {
    veer::Localization loc;
    std::string err;
    assert(loc.loadFromFiles("android_assets/assets/localization/hi.json",
                             "android_assets/assets/localization/en.json", err));
    assert(loc.language() == veer::Language::Hindi);
    assert(loc.tr("devanagari.word1") == "रहस्यमयी");
    assert(loc.tr("devanagari.word2") == "सूर्य-स्तंभ");
    assert(loc.tr("devanagari.word3") == "प्रांगण");
    assert(loc.tr("devanagari.word4") == "सूर्यपुर");
    assert(loc.tr("devanagari.sentence") == "वीर सूर्यपुर गाँव की रक्षा के लिए एक रहस्यमयी यात्रा पर निकलता है।");
    assert(loc.tr("level.w1_l1.title") == "एक रहस्यमयी शुरुआत");

    loc.toggleLanguage();
    assert(loc.language() == veer::Language::English);
    assert(loc.tr("level.w1_l1.title") == "A Mysterious Beginning");
    std::cout << "[PASS] test_localization (Hindi default, 5 Devanagari strings, English toggle)\n";
    return 0;
}
