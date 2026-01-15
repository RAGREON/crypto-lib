#pragma once

#include <concepts>
#include <string>
#include <utility>
#include "./crypto_policies.h"

/// @file crypto.h
/// @brief Public facade for cryptographic policies (symmetric, asymmetric, hash)
/// @details Provides type-safe access to cryptographic policies using template concepts.
/// Policies themselves are private; use the Crpto::Symmetric/Asymmetric/Hash facade.

template<typename Policy, typename... Args>
concept Encryptable = 
  requires(Args&&... args) {
    { Policy::encrypt(args...) } -> std::convertible_to<std::string>;
  };

template<typename Policy, typename... Args>
concept Decryptable = 
  requires(Args&&... args) {
    { Policy::decrypt(args...) } -> std::convertible_to<std::string>;
  };

template<typename Policy>
concept Hashable = 
  requires(const std::string& text) {
    { Policy::hash(text) } -> std::convertible_to<std::string>; 
  };

namespace crypto {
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

  template<typename Policy>
  requires Hashable<Policy>
  [[nodiscard]]
  static std::string
  hash(const std::string& text) {
    return Policy::hash(text);
  }
};