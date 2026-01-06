/**
  * @file crypto_policies.h
  * @brief Public aliases for cryptographic policies.
  *
  * This header exposes user-friendly type aliases for selected
  * cryptographic policies implemented in internal headers such as:
  * `symmetric_policies.h`
  *
  * The aliases here are meant to be used by higher-level
  * cryptographic interfaces. This is meant to keep the implementation 
  * details hidden from the users of the library.
*/

#pragma once

#include "./symmetric_policies.h"

/**
  * @brief Public alias for Caesar Cipher Policy
  *
  * @see crypto::internal::CaesarPolicy
*/
using Caesar = crypto::internal::CaesarPolicy;

/**
  * @brief Public alias for Playfair Policy
  *
  * @see crypto::detail::PlayFair
*/
using PlayFair = crypto::internal::PlayFairPolicy;