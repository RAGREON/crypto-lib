/**
  * @file symmetric_policies.h
  * @brief  Concepts and internal implementations for 
  *         symmetric cryptographic policies.
  *
  * This header defines the required interface and internal
  * implementations for symmetric policies.
*/

#pragma once

#include <concepts>
#include <string>
#include <string_view>

/**
  * @brief Category tag for symmetric cryptographic policies.
  *
  * Used to classify policies at compile time with concepts.
*/

struct SymmetricTag {};

namespace crypto {
  /** 
    * @brief Concept defining a symmetric cryptographic policy.
    * 
    * A symmetric policy must expose a nested type `category`
    * equal to SymmetricTag.
  */
  template<typename T>
  concept SymmetricPolicy = 
    requires { typename T::category; } && 
    std::same_as<typename T::category, SymmetricTag>;

  /**
    * @brief Policy dispatcher for symmetric cryptographic policies.
    *
    * This class provides a uniform interface for encryption
    * and decryption using a symmetric policy.
    *
    * @tparam P A type satisfying SymmetricPolicy.
  */
  template<typename P>
  requires SymmetricPolicy<P>
  struct Symmetric;
}

/** @internal */
namespace crypto::internal {
  /** 
    * @brief Caesar Cipher Policy Implementation
  */
  struct CaesarPolicy {
    using category = SymmetricTag;

  private:
    static std::string 
    process(std::string_view text, int key) noexcept;

   static std::string
    encrypt(std::string_view plainText, int key);

    static std::string
    decrypt(std::string_view cipherText, int key);

    template<typename P>
    requires ::crypto::SymmetricPolicy<P>
    friend struct ::crypto::Symmetric;
  };

  /** 
    * @brief Playfair Policy Implementation
  */
  struct PlayFairPolicy { 
    using category = SymmetricTag;

  private:
    static std::string 
    process(std::string_view text, const std::string_view key) noexcept;

    static std::string
    encrypt(std::string_view plainText, const std::string_view key);

    static std::string
    decrypt(std::string_view cipherText, const std::string_view key);

    template<typename P>
    requires ::crypto::SymmetricPolicy<P>
    friend struct ::crypto::Symmetric;
  };
}
