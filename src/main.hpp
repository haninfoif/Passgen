#ifndef PASS_GEN_HPP
#define PASS_GEN_HPP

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

  //creating a dictionary to associate enum itens with the characters they have
const std::unordered_map<CharGroup, std::string> items_with_their_characters = {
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
  
        switch (selected_group) {
          case LOWER: run_options.has_lower = true; break;
          case UPPER: run_options.has_upper = true; break;
          case DIGITS: run_options.has_digits = true; break;
          case LOGOGRAMS: run_options.has_logograms = true; break;
          case PUNCTUATION: run_options.has_punctuation = true; break;
          case QUOTES: run_options.has_quotes = true; break;
          case SLASHES: run_options.has_slashes = true; break;
          case MATH: run_options.has_math = true; break;
          case BRACES: run_options.has_braces = true; break;
          case ALL: run_options.has_all_groups = true; break;
        }
      }
  
      //If to verify "--help" e "-h"
      if (strcmp(argv[ct], "--help") == 0 || strcmp(argv[ct], "-h") == 0){ //strcmp returns 0 if strings are equal
        usage();
      }
      
      //If that determines the lenght of the password
      if (strcmp(argv[ct], "--len") == 0){ //Find the call "--len" or "-l" on the input
  
        if (ct + 1 >= argc) { //if the next argument is greater than the count of arguments
          std::cerr << "Missing value\n"; //n sei se tem uma frase melhor, vamo vendo
          usage();
          exit(1);
        }
  
        const char* nextArgument{ argv[ct + 1] };

        bool valid_number = true;

        //checking if it is a negative number
        if (nextArgument[0] == '-' && std::all_of(nextArgument + 1, nextArgument + strlen(nextArgument), ::isdigit)) {
          valid_number = false; 
        } else {
          //nextArgument is the first element of the array (because a string is an array of chars), nextArgument + strlen(nextArgument) is the element just past the last element of the array, and ::isdigit is a predicate that will verify if all chars are digits
          if(!std::all_of(nextArgument, nextArgument + strlen(nextArgument), ::isdigit)) { //if not all chars are digits
            std::cerr << "Invalid value. Not all characters are numbers.\n";
            valid_number = false;
            usage();
            exit(1);
          }
        }
  
        if(!valid_number) { //did this bc the program was interpreting '-' as a part of the number and returning the error that was saying it was not a number.
          std::cerr << "Invalid value. The length needs to be greater than zero.\n";
          usage();
          exit(1);
        }
        
        if (std::stoul(argv[ct + 1]) == 0) {
          std::cerr << "Invalid value. The length needs to be greater than zero.\n";
          usage();
          exit(1);
        }

        run_options.pass_length = std::stoul(argv[ct + 1]); //convert the next input to unsigned long and set it as pass.length
        //adicionar o de strength

      } else if (argv[ct][0] == '-') {
        if (flags_with_their_items.find(argv[ct]) == flags_with_their_items.end()){
          std::cerr << "You requested an option that is not available.\n";
          usage();
          exit(1);
        }
      }
  };
  }
  
  std::string including_characters(const RunningOptions& run_options) {
    std::string characters_included = ""; //string where all characters that are eligible to be used in the password will be stored
  
    if (run_options.has_all_groups) {
          //& is here bc will allow the loop to access items...characters directly, not creating a copy
      for (const auto& items : items_with_their_characters) { //for all the items in the dictionary items...characters
  
        //CURIOSIDADE PRA THEO E VAMOS DECIDIR SE FAZEMOS ISSO OU NAO
        //esse loop acima eh a mesma coisa que
          //for (auto it = items_with_their_characters.begin(); it != items_with_their_characters.end(); ++it)
        //porém esse auto it seria um ponteiro. está apontando para o inicio do dicionario. ai ficaria
         //characters_included += it->second
       //que nem daquela vez lá em cima. acho melhor fazermos só de uma forma. 
  
        characters_included += items.second; //items is an object, not a pointer, so we use .
      }    
    } else {
      if (run_options.has_lower) {
        characters_included += items_with_their_characters.at(LOWER); //.at(key) returns the value of the key. it is safer than [key] 
      }
      if (run_options.has_upper) {
        characters_included += items_with_their_characters.at(UPPER);
      }
      if (run_options.has_digits) {
        characters_included += items_with_their_characters.at(DIGITS);
      }
      if (run_options.has_logograms) {
        characters_included += items_with_their_characters.at(LOGOGRAMS);
      }
      if (run_options.has_punctuation) {
        characters_included += items_with_their_characters.at(PUNCTUATION);
      }
      if (run_options.has_quotes) {
        characters_included += items_with_their_characters.at(QUOTES);
      }
      if (run_options.has_slashes) {
        characters_included += items_with_their_characters.at(SLASHES);
      }
      if (run_options.has_math) {
        characters_included += items_with_their_characters.at(MATH);
      }
      if (run_options.has_braces) {
        characters_included += items_with_their_characters.at(BRACES);
      }
    }
  
    return characters_included;
  }
  
  std::string generate_password(const RunningOptions& run_options) {
    std::string characters_included = including_characters(run_options);
    std::cout << "Caracteres finais incluídos: " << characters_included << "\n";
  
    //agr fzr o embaralhamento, vai theo confio em vc
    // TODO 
     /* - primeiro limitar a quantidade de caracteres da senha pra quantidade que o usuario pediu (e, se ele não pediu, limitar pra 7)
      - depois selecionar aleatoriamente um caractere disponivel em characters_included pra compor a senha. pode se repetir ou não, isso vai ser aleatório. fazer isso até todos os grupos selecionados serem incluídos
      - faça daquela forma q o prof sugeriu, do dado e tals, como ta no README.md
      - se o usuario pediu mais grupos do que quantidade de caracteres, ajustar a quantidade de caracteres que a senha deve ter
    */
  
    size_t pass_length = run_options.pass_length;
  
    size_t groups_the_user_want = 0;
    if (run_options.has_lower) ++groups_the_user_want;
    if (run_options.has_upper) ++groups_the_user_want;
    if (run_options.has_digits) ++groups_the_user_want;
    if (run_options.has_logograms) ++groups_the_user_want;
    if (run_options.has_punctuation) ++groups_the_user_want;
    if (run_options.has_quotes) ++groups_the_user_want;
    if (run_options.has_slashes) ++groups_the_user_want;
    if (run_options.has_math) ++groups_the_user_want;
    if (run_options.has_braces) ++groups_the_user_want;
  
    if (pass_length < groups_the_user_want) {
      pass_length = groups_the_user_want;
    }
  
    std::string password;
    
    return password;
  }
  
  std::string password_quality(std::string_view password) {
    // TODO Add your code here
    return "Weak";
  }
#endif
