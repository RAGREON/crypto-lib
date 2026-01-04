#pragma once

#include <concepts>
#include <string>
#include <utility>
#include "./crypto_tags.h"
#include "./crypto_policies.h"

/// @file crypto.h
/// @brief Public facade for cryptographic policies (symmetric, asymmetric, hash)
/// @details Provides type-safe access to cryptographic policies using template concepts.
/// Policies themselves are private; use the Crpto::Symmetric/Asymmetric/Hash facade.

namespace crypto::detail {
  struct CaesarPolicy;
  struct PlayFairPolicy;
}

using Caesar = crypto::detail::CaesarPolicy;
using PlayFair = crypto::detail::PlayFairPolicy;

template<typename Policy, typename... Args>
concept Encryptable = requires(Args&&... args) {
  { Policy::encrypt(args...) } -> std::convertible_to<std::string>;
};

template<typename Policy, typename... Args>
concept Decryptable = requires(Args&&... args) {
  { Policy::decrypt(args...) } -> std::convertible_to<std::string>;
};

namespace Crypto {

template<typename Policy>
requires SymmetricPolicy<Policy>
struct Symmetric {
  template<typename... Args>
  requires Encryptable<Policy, Args...>
  [[nodiscard]]
  static std::string 
  encrypt(Args&&... args) {
    return Policy::encrypt(std::forward<Args>(args)...);
  }

  template<typename... Args>
  requires Decryptable<Policy, Args...>
  [[nodiscard]]
  static std::string
  decrypt(Args&&... args) {
    return Policy::decrypt(std::forward<Args>(args)...);
  }
};

};