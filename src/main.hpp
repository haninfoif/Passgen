#ifndef PASS_GEN_HPP
#define PASS_GEN_HPP

/**
 * @file main.hpp
 * @brief header file for the password generation program
 * 
 * This file contains the declarations of structures, enums, and function prototypes.
 */

#include "../lib/zxcvbn.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <random>
#include <stdio.h>
#include <string>
#include <string.h>
#include <stdlib.h> 
#include <string_view>
#include <unordered_map>

//== Some default values.
/**
 * @brief default length of the generated password.
 */
constexpr size_t default_pass_length{ 7 };

/**
 * @struct RunningOptions
 * @brief stores the options passed in via CLI.
 */
struct RunningOptions {
  size_t pass_length{ default_pass_length };  //!< Password length.
  bool show_password_strength{ false };
  bool has_lower{ false };
  bool has_upper{ false };
  bool has_digits{ false };
  bool has_logograms{ false };
  bool has_punctuation{ false };
  bool has_quotes{ false };
  bool has_slashes{ false };
  bool has_math{ false };
  bool has_braces{ false };
  bool has_all_groups{ false };
};

/**
 * @enum CharGroup
 * @brief enumeration of character groups
 * 
 * Each value represents a group of characters that can be included in the password.
 */
enum CharGroup : std::uint8_t { //Chargroup to be the index of the array of booleans "bools"
    LOWER = 0,   //!< a-z
    UPPER,       //!< A-Z
    DIGITS,      //!< 0-9
    LOGOGRAMS,   //!< # $ % \* @ ^ ` ~
    PUNCTUATION, //!< . , ; :
    QUOTES,      //!< " '
    SLASHES,     //!< \ / | \_ -
    MATH,        //!< < > \* + ! ? =
    BRACES,      //!< } { ] [ ) (
    ALL,         //!< All groups above.
    STRENGTH     //Show the password strength
  };

/**
 * @brief Mapping of CLI flags to their corresponding character groups.
 * 
 * This unordered map associates CLI flags (e.g., "--lower", "-l") with their respective
 * character groups from the CharGroup enumeration.
 */
const std::unordered_map<std::string, CharGroup> flags_with_their_items = {
    {"--lower", LOWER}, {"-l", LOWER},
    {"--upper", UPPER}, {"-u", UPPER},
    {"--digits", DIGITS}, {"-d", DIGITS},
    {"--logograms", LOGOGRAMS}, {"-o", LOGOGRAMS},
    {"--punctuation", PUNCTUATION}, {"-p", PUNCTUATION},
    {"--quotes", QUOTES}, {"-q", QUOTES},
    {"--slashes", SLASHES}, {"-s", SLASHES},
    {"--math", MATH}, {"-m", MATH},
    {"--braces", BRACES}, {"-b", BRACES},
    {"--all-groups", ALL}, {"-a", ALL},
    {"--strength", STRENGTH}, {"-t", STRENGTH}
  };

/**
 * @brief Mapping of character groups to their respective characters.
 * 
 * This unordered map associates each character group (from the CharGroup enumeration)
 * with a string containing the characters in that group.
 */
std::unordered_map<std::uint8_t, std::string> items_with_their_characters = {
    {LOWER, "abcdefghijklmnopqrstuvwxyz"},
    {UPPER, "ABCDEFGHIJKLMNOPQRSTUVWXYZ"},
    {DIGITS, "0123456789"},
    {LOGOGRAMS, "#$%&@^`~"},
    {PUNCTUATION, ".,;:"},
    {QUOTES, "\"\'"}, //the \ is necessary for the program identify the " and '
    {SLASHES, "\\/|_-"},
    {MATH, "*+=!?"},
    {BRACES, "{}[]()"}
  };

/**
 * @brief Displays the help screen and error message.
 * 
 * Detailed documentation for this function is provided in the implementation file.
 * 
 * @see usage()
 */
void usage(std::string_view msg = "");

/**
 * @brief Vector to track which character groups are selected.
 * 
 * This vector has 10 elements (0 to 9), corresponding to the CharGroup enumeration.
 * Each element is initialized to false, indicating that no character groups are selected by default.
 */
std::vector<bool> bools(ALL + 1, false);

/**
 * @brief Validates and parses the command-line arguments.
 * 
 * Detailed documentation for this function is provided in the implementation file.
 * 
 * @see validate_arguments()
 */
void validate_arguments(int argc, char* argv[], RunningOptions& run_options);

/**
 * @brief Generates a password based on the provided options.
 * 
 * Detailed documentation for this function is provided in the implementation file.
 * 
 * @see generate_password()
 */  
std::string generate_password(RunningOptions& run_options);

/**
 * @brief Evaluates the strength of a password.
 * 
 * Detailed documentation for this function is provided in the implementation file.
 * 
 * @see password_quality()
 */  
std::string password_quality(std::string_view password);

#endif