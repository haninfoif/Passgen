#include "main.hpp"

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


  for (int i = 0; i < 10; ++i) {
    std::cout << bools[i] << "\n";
  }
  std::cout << items_with_their_characters[0][0];

  return EXIT_SUCCESS;
}