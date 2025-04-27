#ifndef PASS_GEN_HPP
#define PASS_GEN_HPP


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
    STRENGTH     //Show the password strength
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
    {"--all-groups", ALL}, {"-a", ALL},
    {"--strength", STRENGTH}, {"-t", STRENGTH}
  };

  //creating a dictionary to associate enum itens with the characters they have
std::unordered_map<std::uint8_t , std::string> items_with_their_characters = {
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

  std::vector<bool> bools(ALL + 1, false); //ALL equals 9 at enum CharGroup, and sums 1 bc LOWER equals 0. that is, the vector has 10 indexes. we start all items with false value.
  /// Validates and parses the command line arguments
void validate_arguments(int argc, char* argv[], RunningOptions& run_options) {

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
          case STRENGTH: run_options.show_password_strength = true; break;
        }
      }
  
      //If to verify "--help" e "-h"
      if (strcmp(argv[ct], "--help") == 0 || strcmp(argv[ct], "-h") == 0){ //strcmp returns 0 if strings are equal
        usage();
        exit(0);
      }
      
      //If that determines the lenght of the password
      if (strcmp(argv[ct], "--len") == 0){ //Find the call "--len" or "-l" on the input
  
        if (ct + 1 >= argc) { //if the next argument is greater than the count of arguments
          std::cerr << "Missing value\n";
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
  
  std::string generate_password(RunningOptions& run_options) {
    //count how many groups the user want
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
    if (run_options.has_all_groups){
      groups_the_user_want = 9;
    }
  
    if (pass_length < groups_the_user_want) {
      pass_length = groups_the_user_want; //if the number of groups is higher than pass_length, increase pass_length
    }

    if (groups_the_user_want == 0){
      groups_the_user_want = 1;
      run_options.has_lower = true;
      bools[0] = true;
    }

    //random seeds generator to be used as parameter of the shuffle function
    std::random_device rd;
    std::mt19937 g(rd());

    if (run_options.has_all_groups) { //shuffle all the groups if has_all_groups is true
      std::shuffle(items_with_their_characters.at(LOWER).begin(), items_with_their_characters.at(LOWER).end(), g);
      std::shuffle(items_with_their_characters.at(UPPER).begin(), items_with_their_characters.at(UPPER).end(), g);
      std::shuffle(items_with_their_characters.at(DIGITS).begin(), items_with_their_characters.at(DIGITS).end(), g);
      std::shuffle(items_with_their_characters.at(LOGOGRAMS).begin(), items_with_their_characters.at(LOGOGRAMS).end(), g);
      std::shuffle(items_with_their_characters.at(PUNCTUATION).begin(), items_with_their_characters.at(PUNCTUATION).end(), g);
      std::shuffle(items_with_their_characters.at(QUOTES).begin(), items_with_their_characters.at(QUOTES).end(), g);
      std::shuffle(items_with_their_characters.at(SLASHES).begin(), items_with_their_characters.at(SLASHES).end(), g);
      std::shuffle(items_with_their_characters.at(MATH).begin(), items_with_their_characters.at(MATH).end(), g);
      std::shuffle(items_with_their_characters.at(BRACES).begin(), items_with_their_characters.at(BRACES).end(), g);
      for (size_t i{0}; i < 9; i++){ //turn the array of booleans true
        bools[i] = true;
      }

} else {
  //shuffle lower group if has_lower is true
  if (run_options.has_lower) {
    std::shuffle(items_with_their_characters.at(LOWER).begin(), items_with_their_characters.at(LOWER).end(), g);
  }
  //shuffle upper group if has_upper is true
  if (run_options.has_upper) {
    std::shuffle(items_with_their_characters.at(UPPER).begin(), items_with_their_characters.at(UPPER).end(), g);
  }
  //shuffle lower digitsif has_digits is true
  if (run_options.has_digits) {
    std::shuffle(items_with_their_characters.at(DIGITS).begin(), items_with_their_characters.at(DIGITS).end(), g);
  }
  //shuffle digits group if has_digits is true
  if (run_options.has_logograms) {
    std::shuffle(items_with_their_characters.at(LOGOGRAMS).begin(), items_with_their_characters.at(LOGOGRAMS).end(), g);
  }
  //shuffle punctuation group if has_puntuation is true
  if (run_options.has_punctuation) {
    std::shuffle(items_with_their_characters.at(PUNCTUATION).begin(), items_with_their_characters.at(PUNCTUATION).end(), g);
  }
  //shuffle quotes group if has_quotes is true
  if (run_options.has_quotes) {
    std::shuffle(items_with_their_characters.at(QUOTES).begin(), items_with_their_characters.at(QUOTES).end(), g);
  }
  //shuffle slashes group if has_slashes is true
  if (run_options.has_slashes) {
    std::shuffle(items_with_their_characters.at(SLASHES).begin(), items_with_their_characters.at(SLASHES).end(), g);
  }
  //shuffle math group if has_math is true
  if (run_options.has_math) {
    std::shuffle(items_with_their_characters.at(MATH).begin(), items_with_their_characters.at(MATH).end(), g);
  }
  //shuffle braces group if has_braces is true
  if (run_options.has_braces) {
    std::shuffle(items_with_their_characters.at(BRACES).begin(), items_with_their_characters.at(BRACES).end(), g);
  }
} 


    std::string password;

std::vector<size_t> index(9, 0); // create a vector with zero's to represent the index of the groups in item_with_their_characters
while (password.size() < pass_length) { //run this password.size() times
    for (size_t inc1 = 0; inc1 < 9; inc1++) { //scan the array of booleans 
        if (bools[inc1]) { //verify if the user request the options (-l, -u...)
            if (index[inc1] >= items_with_their_characters[inc1].size()) { 
                index[inc1] = 0; //reset the index if all the characters has been used
            }
            
            password += items_with_their_characters[inc1][index[inc1]]; //write the password with the character index[inc1] of the group inc1
            index[inc1]++; //increment the index of the group used
            
            if (password.size() == pass_length) {
                break;
            }
        }
    }
}
    std::shuffle(password.begin(), password.end(), g); //shuffle the password for better security
    return password;
  }
  
  std::string password_quality(std::string_view password) {
    const char* password_cstr = password.data();
    ZxcvbnInit(); //init the library
    auto entropy{ZxcvbnMatch(password.data(), nullptr, nullptr)}; 
    //entropy is the calculus that the library do to determines the strength of the password

    //specifications of password strength as mentioned in author.md
    if (entropy <= 10){
      return "Very Weak";
    }
    else if (10 < entropy && entropy < 25){
      return "Weak";
    }
    else if (25 <= entropy && entropy < 45){
      return "Medium";
    }
    else if (45 <= entropy && entropy < 65){
      return "Strong";
    }
    else if (65 <= entropy && entropy < 80){
      return "Very Strong";
    }
    else if (entropy >= 80){
      return "Excelent";
    }
    else{
      return "Can't Calclate the strength";
    }
    
}
#endif
