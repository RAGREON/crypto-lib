#include <iostream>
#include <crypto_policies.h>
#include <crypto.h>

int main(int argc, char** argv) {
  std::string plain = "HELLO WORLD";
  int key = 3;

  std::string cipher = Crypto::Symmetric<Caesar>::encrypt(plain, key);

  std::cout << "Plain: " << plain << "\n";
  std::cout << "Cipher: " << cipher << "\n";

  return 0;
}