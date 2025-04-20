#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <random>
#include <sstream>
#include <stdio.h>
#include <string>
#include <string.h>
#include <stdlib.h> 
#include <string_view>
#include <unordered_map>

//== Some default values.
constexpr size_t default_pass_length{ 7 };

/// This struct stores the options passed in via CLI.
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
};

//creating a dictionary to associate flags with enum items
const std::unordered_map<std::string, CharGroup> flags_with_their_items = { //strings will be the key, CharGroup (the enum) is the type of the items in enum CharGroup. also, this is const bc it's not supposed to change. the flags will alway be the same
  {"--lower", LOWER}, {"-l", LOWER},
  {"--upper", UPPER}, {"-u", UPPER},
  {"--digits", DIGITS}, {"-d", DIGITS},
  {"--logograms", LOGOGRAMS}, {"-o", LOGOGRAMS},
  {"--punctuation", PUNCTUATION}, {"-p", PUNCTUATION},
  {"--quotes", QUOTES}, {"-q", QUOTES},
  {"--slashes", SLASHES}, {"-s", SLASHES},
  {"--math", MATH}, {"-m", MATH},
  {"--braces", BRACES}, {"-b", BRACES},
  {"--all-groups", ALL}, {"-a", ALL}
};

/// Show help screen and error message
void usage(std::string_view msg = "") {
  std::cout << "This program generates passwords of specific length based on the selection of groups of characters." << std::endl;
  std::cout << "Usage: passgen [<options>]" << std::endl;
  std::cout << "--len n        Size of the password (default is 7)." << std::endl;
  std::cout << "-l, --lower        Add letter in [a-z]." << std::endl;
  std::cout << "-u, --upper        Add letter in [A-Z]." << std::endl;
  std::cout << "-d, --digits       Add letter in [0-9]." << std::endl;
  std::cout << "-o, --logograms    Add letter in [#$%&@^`~]." << std::endl;
  std::cout << "-p, --punctuation  Add letter in [.,;:]." << std::endl;
  std::cout << "-q, --quotes       Add letter in [\"']." << std::endl;
  std::cout << "-s, --slashes      Add letter in [\\/|_-]." << std::endl;
  std::cout << "-m, --math         Add letter in [*+!?=]." << std::endl;
  std::cout << "-b, --braces       Add letter in [{}[]()]." << std::endl;
  std::cout << "-a, --all-groups   Add letter from all the above groups." << std::endl;
  std::cout << "-t, --strength     Show password strength classification." << std::endl;
  std::cout << "-h, --help         Show this help screen." << std::endl;
}

/// Validates and parses the command line arguments
void validate_arguments(int argc, char* argv[], RunningOptions& run_options) {
  std::vector<bool> bools(ALL + 1, false); //ALL equals 9 at enum CharGroup, and sums 1 bc LOWER equals 0. that is, the vector has 10 indexes. we start all items with false value.

  for(int ct{0}; ct < argc ; ++ct){ //Scan the inputed array
    auto it { flags_with_their_items.find(argv[ct]) }; //find the key argv[ct] in flags...items, which is, i.e., "--lower"
    if (it != flags_with_their_items.end()) { //.find() returns .end() if nothing is found with that flag
      CharGroup selected_group { it -> second }; //-> second returns the value of the dictionary (it has two items, the key and the value. i.e., the key is "--lower" and the value is "LOWER")
      bools[selected_group] = true; //the selected group is true, the others are false
    }

    //If to verify "--help" e "-h"
    if (strcmp(argv[ct], "--help") == 0 || strcmp(argv[ct], "-h") == 0){ //strcmp returns 0 if strings are equal
      usage();
    }
    
    //If that determines the lenght of the password
    if (strcmp(argv[ct], "--len") == 0){ //Find the call "--len" or "-l" on the input

      if (ct + 1 >= argc) { //if the next argument is greater than the count of arguments
        std::cerr << "Missing value\n"; //n sei se tem uma frase melhor, vamo vendo
        exit(1); //ends the program
      }

      const char* nextArgument{ argv[ct + 1] };

      //nextArgument is the first element of the array (because a string is an array of chars), nextArgument + strlen(nextArgument) is the element just past the last element of the array, and ::isdigit is a predicate that will verify if all chars are digits
      if(!std::all_of(nextArgument, nextArgument + strlen(nextArgument), ::isdigit)) { //if not all chars are digits
        std::cerr << "Invalid value. Not all characters are numbers.\n";
        exit(1);
      }

      run_options.pass_length = std::stoul(argv[ct + 1]); //convert the next input to unsigned long and set it as pass.length
    }
}
}

std::string generate_password(const RunningOptions& run_options) {
  // TODO Add your code here.
  std::string password;

  return password;
}

std::string password_quality(std::string_view password) {
  // TODO Add your code here
  return "Weak";
}

int main(int argc, char* argv[]) {

  RunningOptions run_options;  // Stores incoming arguments.

  // (1) Validate command line arguments.
  std::cout << "Welcome to passgen v 1.0, © DIMAp 2025\n\n";
  validate_arguments(argc, argv, run_options);

  // (2) Generate password.
  auto password = generate_password(run_options);
  std::cout << ">>> The generated password is:\n" << password << "\n\n";

  // (3) Show password quality if requested.
  if (run_options.show_password_strength) {
    std::cout << ">>> Password strength: " << password_quality(password) << "\n\n";
  }

  return EXIT_SUCCESS;
}