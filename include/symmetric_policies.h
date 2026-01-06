#pragma once

#include <concepts>
#include "./crypto_tags.h"

namespace Crypto {
  template<typename T>
  concept SymmetricPolicy = requires {
    typename T::category; } && std::same_as<typename T::category, SymmetricTag>;
  

  template<typename P>
  requires SymmetricPolicy<P>
  struct Symmetric;
}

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
}
