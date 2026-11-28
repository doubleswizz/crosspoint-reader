#include "BookOrbitStore.h"

#include <Logging.h>
#include <ObfuscationUtils.h>

#include <cctype>

namespace {

bool endsWithIgnoreCase(const std::string& s, const char* suffix) {
  const size_t suffixLen = std::char_traits<char>::length(suffix);
  if (s.size() < suffixLen) return false;
  const size_t offset = s.size() - suffixLen;
  for (size_t i = 0; i < suffixLen; ++i) {
    if (std::tolower(static_cast<unsigned char>(s[offset + i])) !=
        std::tolower(static_cast<unsigned char>(suffix[i]))) {
      return false;
    }
  }
  return true;
}

std::string normalizeServerUrl(const std::string& raw) {
  size_t start = 0;
  size_t end = raw.size();
  while (start < end && std::isspace(static_cast<unsigned char>(raw[start]))) ++start;
  while (end > start && std::isspace(static_cast<unsigned char>(raw[end - 1]))) --end;
  if (start >= end) return {};

  std::string url = raw.substr(start, end - start);
  if (url.find("://") == std::string::npos) {
    url.insert(0, "https://");
  }
  while (!url.empty() && url.back() == '/') {
    url.pop_back();
  }
  if (endsWithIgnoreCase(url, "/api/v1/koreader")) {
    url.erase(url.size() - 16);
  } else if (endsWithIgnoreCase(url, "/api/v1")) {
    url.erase(url.size() - 7);
  }
  while (!url.empty() && url.back() == '/') {
    url.pop_back();
  }
  return url;
}

}  // namespace

void BookOrbitStore::toJson(JsonDocument& doc) const {
  doc["enabled"] = config.enabled;
  doc["serverUrl"] = config.serverUrl;
  doc["username"] = config.username;
  doc["apiKey_obf"] = obfuscation::obfuscateToBase64(config.apiKey);
  doc["syncOnOpen"] = config.syncOnOpen;
  doc["syncOnClose"] = config.syncOnClose;
  doc["periodicSyncMinutes"] = config.periodicSyncMinutes;
}

bool BookOrbitStore::fromJson(JsonVariantConst doc) {
  config.enabled = doc["enabled"] | false;
  const std::string rawUrl = doc["serverUrl"] | "";
  config.serverUrl = normalizeServerUrl(rawUrl);
  if (config.serverUrl != rawUrl) {
    requestResave();
  }
  config.username = doc["username"] | "";
  config.syncOnOpen = doc["syncOnOpen"] | true;
  config.syncOnClose = doc["syncOnClose"] | true;
  config.periodicSyncMinutes = doc["periodicSyncMinutes"] | 0;

  if (doc["apiKey_obf"].is<const char*>()) {
    config.apiKey = obfuscation::deobfuscateFromBase64(doc["apiKey_obf"].as<const char*>());
  } else if (doc["apiKey"].is<const char*>()) {
    config.apiKey = doc["apiKey"].as<const char*>();
    requestResave();
  } else {
    config.apiKey.clear();
  }

  LOG_DBG("BKO", "Loaded BookOrbit config (enabled=%d, url=%s)", config.enabled, config.serverUrl.c_str());
  return true;
}

void BookOrbitStore::setConfig(const BookOrbitConfig& newConfig) {
  config = newConfig;
  config.serverUrl = normalizeServerUrl(config.serverUrl);
  requestResave();
}

void BookOrbitStore::setEnabled(bool enabled) {
  config.enabled = enabled;
  requestResave();
}

void BookOrbitStore::setServerUrl(const std::string& url) {
  config.serverUrl = normalizeServerUrl(url);
  requestResave();
}

void BookOrbitStore::setApiKey(const std::string& key) {
  config.apiKey = key;
  requestResave();
}

void BookOrbitStore::setUsername(const std::string& user) {
  config.username = user;
  requestResave();
}

void BookOrbitStore::setSyncOnOpen(bool val) {
  config.syncOnOpen = val;
  requestResave();
}

void BookOrbitStore::setSyncOnClose(bool val) {
  config.syncOnClose = val;
  requestResave();
}

void BookOrbitStore::setPeriodicSyncMinutes(uint8_t minutes) {
  config.periodicSyncMinutes = minutes;
  requestResave();
}
