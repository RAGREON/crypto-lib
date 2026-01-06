#include "../include/symmetric_policies.h"
#include <cctype>

namespace crypto::interanl {
  std::string
  PlayFairPolicy::process(std::string_view text, const std::string_view key) noexcept {
  }

  static std::string
  encrypt(std::string_view plainText, const std::string_view key);

  static std::string
  decrypt(std::string_view cipherText, const std::string_view key);
}