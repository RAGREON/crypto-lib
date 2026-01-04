#pragma once

#include <string>
#include <string_view>
#include <concepts>
#include "./crypto_tags.h"

/// @file crypto_policies.h
/// @brief Defines various cryptographic policies.
/// @details Implemenation of internal logic of cryptographic policies.

namespace Crypto {
template<typename T>
concept SymmetricPolicy = requires { 
  typename T::category; } && std::same_as<typename T::category, SymmetricTag>;

template<typename T>
concept AsymmetricPolicy = requires { 
  typename T::category; } && std::same_as<typename T::category, AsymmetricTag>;

template<typename Policy>
requires SymmetricPolicy<Policy>
struct Symmetric;

template<typename Policy>
requires AsymmetricPolicy<Policy>
struct Asymmetric;
};

namespace crypto::detail {

struct CaesarPolicy {
  using category = SymmetricTag;

private:
  static std::string 
  process(std::string_view text, int key) noexcept;

  static std::string
  encrypt(std::string_view plainText, int key);

  static std::string
  decrypt(std::string_view cipherText, int key);

  template<typename Policy>
  requires ::Crypto::SymmetricPolicy<Policy>
  friend struct ::Crypto::Symmetric;
};

struct PlayFairPolicy { 
  using category = SymmetricTag;

private:
  static std::string 
  process(std::string_view text, const std::string& key) noexcept;

  static std::string
  encrypt(std::string_view plainText, const std::string& key);

  static std::string
  decrypt(std::string_view cipherText, const std::string& key);

  template<typename Policy>
  requires ::Crypto::SymmetricPolicy<Policy>
  friend struct ::Crypto::Symmetric;
};

}