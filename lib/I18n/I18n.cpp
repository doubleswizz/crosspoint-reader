#include "I18n.h"

#include <cstddef>
#include <cstring>

#include "I18nStrings.h"

using namespace i18n_strings;

I18n& I18n::getInstance() {
  static I18n instance;
  return instance;
}

const char* I18n::get(StrId id) const {
  const auto index = static_cast<size_t>(id);
  if (index >= static_cast<size_t>(StrId::_COUNT)) {
    return "???";
  }

#if defined(CROSSPOINT_ENGLISH_ONLY) && CROSSPOINT_ENGLISH_ONLY
  return STRINGS_EN_DATA + (OFFSETS_EN[index] & 0x7FFF);
#else
  // Use generated helper function - no hardcoded switch needed!
  const LangStrings lang = getLanguageStrings(_language);

  // If bit 15 of the offset is set, apply the offset to the English lookup table
  const uint16_t off = lang.offsets[index];
  if (off & 0x8000) return STRINGS_EN_DATA + (off & 0x7FFF);
  return lang.data + off;
#endif
}

void I18n::setLanguage(Language lang) {
#if defined(CROSSPOINT_ENGLISH_ONLY) && CROSSPOINT_ENGLISH_ONLY
  (void)lang;
  _language = Language::EN;
#else
  if (lang >= Language::_COUNT) {
    return;
  }
  _language = lang;
#endif
}

const char* I18n::getLanguageName(Language lang) const {
#if defined(CROSSPOINT_ENGLISH_ONLY) && CROSSPOINT_ENGLISH_ONLY
  (void)lang;
  return "English";
#else
  const auto index = static_cast<size_t>(lang);
  if (index >= static_cast<size_t>(Language::_COUNT)) {
    return "???";
  }
  return LANGUAGE_NAMES[index];
#endif
}

Language I18n::languageFromCode(const char* code) {
#if defined(CROSSPOINT_ENGLISH_ONLY) && CROSSPOINT_ENGLISH_ONLY
  (void)code;
  return Language::EN;
#else
  for (uint8_t i = 0; i < getLanguageCount(); i++) {
    if (strcmp(code, LANGUAGE_CODES[i]) == 0) return static_cast<Language>(i);
  }
  return Language::EN;
#endif
}
