#include "../include/symmetric_policies.h"
#include <iostream>
#include <array>
#include <cctype>
#include <unordered_map>

namespace crypto::internal {
  std::string
  PlayFairPolicy::process(std::string_view text, std::string_view key, int k) noexcept {
    std::unordered_map<char, std::array<int, 2>> char_map = {};
    char matrix[5][5];
    int row = 0, col = 0, v_count = 1;
    bool visited[26] = { false }; visited[9] = true;

    for (const char& c: key) {
      if (v_count == 26) break;
      char ch = toupper(c);
      int i = (ch - 'A') % 26;
      if (visited[i]) continue;
      if (col == 5) {
        row++;
        col = 0;
      }
      visited[i] = true;
      matrix[row][col++] = ch;
      char_map[ch] = { row, col - 1 };
      v_count++;
    }

    for (int i = 0; i < 26; i++) {
      if (visited[i]) continue;
      if (col == 5) {
        row++;
        col = 0;
      }
      matrix[row][col++] = 'A' + i;
      char_map['A' + i] = { row, col - 1 };
    }

    for (int i = 0; i < 5; i++) {
      for (int j = 0; j < 5; j++) {
        for (const auto& [key, value] : char_map) {
          if (value == std::array<int, 2>{ i, j })
            std::cout << key << " "; 
        }
      }
      std::cout << "\n";
    }

    auto mod = [k](int a) -> int { return ((a + k) % 5 ) % 5; };

    auto get_chars = [&](char a, char b) -> std::string {
      if (char_map[a][1] == char_map[b][1]) {
        return 
          std::string() + 
          matrix[mod(char_map[a][0])][char_map[a][1]] +
          matrix[mod(char_map[b][0])][char_map[b][1]];
      }

      if (char_map[a][0] == char_map[b][0]) {
        return 
          std::string() + 
          matrix[char_map[a][0]][mod(char_map[a][1])] +
          matrix[char_map[b][0]][mod(char_map[b][1])];
      }
      
      return 
        std::string() + 
        matrix[char_map[a][0]][char_map[b][1]] +
        matrix[char_map[b][0]][char_map[a][1]]; 
    };

    std::string result = "";
    std::array<char, 2> chs;
    int current = 0;
    for (int i = 0; i < text.length(); i++) {
      if (!isalpha(text[i])) continue;
      if (current == 2) {
        if (chs[0] == chs[1]) {
          result += get_chars(chs[0], 'Z');
          chs[0] = chs[1];
          current = 1;
          continue;
        }
        result += get_chars(chs[0], chs[1]); 
        current = 0;
      }

      chs[current++] = toupper(text[i]);
    }

    if (current == 1)
      result += get_chars(chs[0], 'Z');
    else
      result += get_chars(chs[0], chs[1]);

    std::cout << "result: " << result << "\n";

    return result;
  }

  std::string
  PlayFairPolicy::encrypt(std::string_view plainText, std::string_view key) {
    return process(plainText, key, 1);
  }

  std::string
  PlayFairPolicy::decrypt(std::string_view cipherText, std::string_view key) {
    return process(cipherText, key, -1);
  }
}