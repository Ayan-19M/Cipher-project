#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "include/caesar_dec.h"
#include "include/caesar_enc.h"
#include "include/subst_dec.h"
#include "include/subst_enc.h"
#include "utils.h"

using namespace std;

// Initialize random number generator in .cpp file for ODR reasons
std::mt19937 Random::rng;

const string ALPHABET = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

const string alphabet = "abcdefghijklmnopqrstuvwxyz";

// Function declarations go at the top of the file so we can call them
// anywhere in our program, such as in main or in other functions.
// Most other function declarations are in the included header
// files.

// When you add a new helper function, make sure to declare it up here!

// This loads the dictionary
vector<string> makeDict() {
  vector<string> dict;
  ifstream file("dictionary.txt");
  string word;
  while (getline(file, word)) {
    dict.push_back(word);
  }

  file.close();
  return dict;
}

/**
 * Print instructions for using the program.
 */
void printMenu();

int main() {
  Random::seed(time(NULL));
  string command;

  vector<string> dictionary = makeDict();

  cout << "Welcome to Ciphers!" << endl;
  cout << "-------------------" << endl;
  cout << endl;

  do {
    printMenu();
    cout << endl << "Enter a command (case does not matter): ";

    // Use getline for all user input to avoid needing to handle
    // input buffer issues relating to using both >> and getline
    getline(cin, command);
    cout << endl;

    if (command == "A" || command == "a") {
      applyRandSubstCipherCommand();
    }

    if (command == "C" || command == "c") {
      caesarEncryptCommand();
    }

    if (command == "D" || command == "d") {
      caesarDecryptCommand(dictionary);
    }

    if (command == "R" || command == "r") {
      string seed_str;
      cout << "Enter a non-negative integer to seed the random number "
              "generator: ";
      getline(cin, seed_str);
      Random::seed(stoi(seed_str));
    }

    cout << endl;

  } while (!(command == "x" || command == "X") && !cin.eof());

  return 0;
}

void printMenu() {
  cout << "Ciphers Menu" << endl;
  cout << "------------" << endl;
  cout << "C - Encrypt with Caesar Cipher" << endl;
  cout << "D - Decrypt Caesar Cipher" << endl;
  cout << "E - Compute English-ness Score" << endl;
  cout << "A - Apply Random Substitution Cipher" << endl;
  cout << "S - Decrypt Substitution Cipher from Console" << endl;
  cout << "F - Decrypt Substitution Cipher from File" << endl;
  cout << "R - Set Random Seed for Testing" << endl;
  cout << "X - Exit Program" << endl;
}

// "#pragma region" and "#pragma endregion" group related functions in this file
// to tell VSCode that these are "foldable". You might have noticed the little
// down arrow next to functions or loops, and that you can click it to collapse
// those bodies. This lets us do the same thing for arbitrary chunks!
#pragma region CaesarEnc

char rot(char c, int amount) {
  // TODO: student
  int num = ALPHABET.find(c, 0);
  num = (num + amount) % 26;
  return ALPHABET[num];
}

string rot(const string& line, int amount) {
  // TODO: student
  string result;
  char temp;
  for (int i = 0; i < line.size(); i++) {
    if (isalpha(line[i]) != 0) {
      temp = toupper(line[i]);
      result.push_back(rot(temp, amount));
    } else if (line[i] == ' ') {
      result.push_back(line[i]);
    }
  }
  return result;
}

void caesarEncryptCommand() {
  string text;
  string amount;
  // printf("Enter the text: ");
  // printf("Enter the text to encrypt: ");
  cout << "Enter the text to encrypt: ";
  // printf("\n");
  getline(cin, text);
  cout << "Enter the number of characters to rotate by: ";
  getline(cin, amount);
  int num = stoi(amount);
  string result = rot(text, num);
  cout << result;
}

#pragma endregion CaesarEnc

#pragma region CaesarDec

void rot(vector<string>& strings, int amount) {
  // TODO: student
  int i = 0;
  while (i < strings.size()) {
    strings[i] = rot(strings[i], amount);
    i++;
  }
}

string clean(const string& s) {
  // TODO: student
  // used same code as the earlier rot function just modified
  string result;
  char temp;
  for (int i = 0; i < s.size(); i++) {
    if (isalpha(s[i]) != 0) {
      temp = toupper(s[i]);
      result.push_back(temp);
    }
  }
  return result;
}

vector<string> splitBySpaces(const string& s) {
  vector<string> result;
  string temp;

  for (int i = 0; i < s.size();) {
    for (int j = i; j < s.size(); j++) {
      if (isalpha(s[j]) != 0) {
        temp.push_back(s[j]);
      } else if (!isalpha(s[j]) || s[j] == ' ') {
        i = j + 1;
        break;
      }
      if (j == s.size() - 1) {
        i = s.size();
      }
    }
    if (temp.size() > 0) {
      result.push_back(temp);
    }
    temp.clear();
  }
  return result;
}

string joinWithSpaces(const vector<string>& words) {
  // TODO: student
  string longS;
  for (string i : words) {
    longS += (i);
    if (i != words[words.size() - 1]) {
      longS += " ";
    }
  }

  return longS;
}

int numWordsIn(const vector<string>& words, const vector<string>& dict) {
  // TODO: student

  int count = 0;

  for (int i = 0; i < words.size(); i++) {
    for (int j = 0; j < dict.size(); j++) {
      if (words[i] == dict[j]) {
        count++;
        break;
      }
    }
  }

  return count;
}

void caesarDecryptCommand(const vector<string>& dict) {
  // TODO:
  int num;
  string words;
  vector<string> wordList;
  string decrypted;
  bool foundAny = false;

  cout << "Enter the text to Caesar decrypt:" << endl;
  getline(cin, words);
  // words = clean(words);
  wordList = splitBySpaces(words);
  // vector<string> base = wordList;
  for (int i = 0; i < 26; i++) {
    vector<string> base = wordList;
    rot(base, i);
    num = numWordsIn(base, dict);
    if (num > base.size() / 2) {
      decrypted = joinWithSpaces(base);
      cout << decrypted << endl;
    }
  }
  if (!foundAny) {
    cout << "No good decryptions found" << endl;
  }
}

#pragma endregion CaesarDec

#pragma region SubstEnc

string applySubstCipher(const vector<char>& cipher, const string& s) {
  // TODO: student
  string changed;
  for (int i = 0; i < s.size(); i++) {
    if (isalpha(s[i]) == 0) {
      changed.push_back(s[i]);
      continue;
    }
    for (int j = 0; j < ALPHABET.size(); j++) {
      if (s[i] == ALPHABET[j] || s[i] == alphabet[j]) {
        changed.push_back(j);
        break;
      }
    }
  }

  for (int i = 0; i < changed.size(); i++) {
    // This conversion part I searched up and found, but its what i was aiming
    // for so I think its fair.
    int index = (unsigned char)changed[i];
    // above specifcally ^^. the rest is my own
    for (int j = 0; j < cipher.size(); j++) {
      if (index == j) {
        changed[i] = cipher[j];
        break;
      }
    }
  }

  return changed;
}

void applyRandSubstCipherCommand() {
  // TODO: student
  string s;
  cout << "text: ";
  getline(cin, s);
  string RandomCipher = applySubstCipher(genRandomSubstCipher(), s);
  cout << RandomCipher << endl;
}

#pragma endregion SubstEnc

#pragma region SubstDec

double scoreString(const QuadgramScorer& scorer, const string& s) {
  // TODO: student
  return 0.0;
}

void computeEnglishnessCommand(const QuadgramScorer& scorer) {
  // TODO: student
}

vector<char> hillClimb(const QuadgramScorer& scorer, const string& ciphertext) {
  // TODO: student
  return vector<char>{};
}

vector<char> decryptSubstCipher(const QuadgramScorer& scorer,
                                const string& ciphertext) {
  // TODO: student
  return vector<char>{};
}

void decryptSubstCipherCommand(const QuadgramScorer& scorer) {
  // TODO: student
}

#pragma endregion SubstDec
