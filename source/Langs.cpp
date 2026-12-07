#include "langs/en.hpp"
#include <cJSON.h>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string_view>
#include <string>

#include <switch.h>
#include "Langs.hpp"

static_assert(Lang::Id_total_number == ENG::strings.size());

SetLanguage language = SetLanguage_ENUS;

namespace {
std::array<std::string, Lang::Id_total_number> overrides;

// Every conversion must match the compiled template, including width and type.
bool compatibleFormat(std::string_view original, std::string_view translated) {
    while (true) {
        const auto a = original.find('%');
        const auto b = translated.find('%');
        if (a == original.npos || b == translated.npos) return a == b;
        original.remove_prefix(a + 1);
        translated.remove_prefix(b + 1);
        const auto end = original.find_first_of("diuoxXfFeEgGaAcsp%");
        if (end == original.npos || !translated.starts_with(original.substr(0, end + 1))) return false;
        original.remove_prefix(end + 1);
        translated.remove_prefix(end + 1);
    }
}
}

void initializeFpsLanguage(std::string locale, std::string& back, std::string& ok) {
    for (auto& value : overrides) value.clear();
    for (char& c : locale) {
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        if (c == '_') c = '-';
    }
    // Follow Ultrahand's selected language; unsupported languages use English.
    if (locale == "en-us" || locale == "en-gb") locale = "en";
    else if (locale == "fr-ca") locale = "fr";
    else if (locale == "es-419") locale = "es";
    else if (locale == "zh-hans") locale = "zh-cn";
    else if (locale == "zh-hant") locale = "zh-tw";
    else if (locale == "pt-pt" || locale == "pt-br") locale = "pt";
    static constexpr std::string_view supported[] = {
        "de", "en", "es", "fr", "it", "ja", "ko", "nl", "pl", "pt", "ru", "uk", "zh-cn", "zh-tw"
    };
    bool found = false;
    for (const auto code : supported) {
        if (locale == code) { found = true; break; }
    }
    if (!found) locale = "en";
    FILE* file = std::fopen(("sdmc:/config/FPSLocker/lang/" + locale + ".json").c_str(), "rb");
    if (!file) return;
    const long length = std::fseek(file, 0, SEEK_END) == 0 ? std::ftell(file) : -1;
    if (length <= 0 || std::fseek(file, 0, SEEK_SET)) { std::fclose(file); return; }
    const size_t size = static_cast<size_t>(length);
    std::unique_ptr<char, decltype(&std::free)> bytes(static_cast<char*>(std::malloc(size + 1)), &std::free);
    const bool read = bytes && std::fread(bytes.get(), 1, size, file) == size;
    std::fclose(file);
    if (!read) return;
    bytes.get()[size] = 0;
    std::unique_ptr<cJSON, decltype(&cJSON_Delete)> doc(
        cJSON_ParseWithLengthOpts(bytes.get(), size + 1, nullptr, true), &cJSON_Delete);
    bytes.reset();
    if (!cJSON_IsObject(doc.get())) return;
    auto lookup = [&](const char* key) {
        return cJSON_GetStringValue(cJSON_GetObjectItemCaseSensitive(doc.get(), key));
    };
    for (size_t i = 0; i < overrides.size(); ++i) {
        const char* original = ENG::strings[i];
        const char* value = lookup(original);
        if (!value && i == Lang::Id_PatchFileDoesntExistMakeIt) value = lookup("Id_PatchFileDoesntExistMakeIt");
        if (!value && i == Lang::Id_NewConfigDownloadedSuccessfully) value = lookup("Id_NewConfigDownloadedSuccessfully");
        if (value && *value && compatibleFormat(original, value)) overrides[i] = value;
    }
    if (const char* value = lookup("Back"); value && *value) back = value;
    if (const char* value = lookup("OK"); value && *value) ok = value;
}

const char* getStringID(std::size_t id) {
    if (id >= overrides.size()) return "";
    return overrides[id].empty() ? ENG::strings[id] : overrides[id].c_str();
}

uint8_t getNacpLanguage() {
    switch(language) {
        case SetLanguage_ENUS:  return 0;
        case SetLanguage_ENGB:  return 1;
        case SetLanguage_JA:    return 2;
        case SetLanguage_FR:    return 3;
        case SetLanguage_DE:    return 4;
        case SetLanguage_ES419: return 5;
        case SetLanguage_ES:    return 6;
        case SetLanguage_IT:    return 7;
        case SetLanguage_NL:    return 8;
        case SetLanguage_FRCA:  return 9;
        case SetLanguage_PT:    return 10;
        case SetLanguage_RU:    return 11;
        case SetLanguage_KO:    return 12;
        case SetLanguage_ZHTW:
        case SetLanguage_ZHHANT:
                                return 13;
        case SetLanguage_ZHCN:
        case SetLanguage_ZHHANS:
                                return 14;
        case SetLanguage_PTBR:  return 15;
        default: return 0;
    }
    return 0;
}