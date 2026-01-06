#include "../include/symmetric_policies.h"
#include <cctype>

namespace crypto::internal {
  std::string
  CaesarPolicy::process(std::string_view text, int key) noexcept {
    std::string result;
    result.reserve(text.size());

    for (const char& c: text) {
      if (!std::isalpha(static_cast<unsigned char>(c))) {
        result += c;
        continue;
      }

      const char base = std::isupper(static_cast<unsigned char>(c)) ? 'A' : 'a';
      result += ((c - base + key) % 26) + base;
    }

    return result;
  }

  std::string 
  CaesarPolicy::encrypt(std::string_view plainText, int key) {
    return process(plainText, key);
  }

  std::string
  CaesarPolicy::decrypt(std::string_view cipherText, int key) {
    return process(cipherText, -key);
  }
}