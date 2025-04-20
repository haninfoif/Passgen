/*
for(int ct{0}; ct < argc ; ++ct){ //Scan the inputed array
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

    //If that verify if the lower characters option will be activated
    if (strcmp(argv[ct], "--lower") == 0 || strcmp(argv[ct], "-l") == 0){
      bools.push_back(true); //push true value to the vector of bools in case the user want lower digits in the password

      run_options.has_lower = true; //n sei se isso é necessário
    } else{ bools.push_back(false); } //return false to the vector bools otherwise

    //If that verify if the upper characters option will be activated
    if (strcmp(argv[ct], "--upper") == 0 || strcmp(argv[ct], "-u") == 0){
      bools.push_back(true); //push true value to the vector of bools in case the user want lower digits in the password
    } else{ bools.push_back(false); } //return false to the vector bools otherwise

    //If that verify if the digits characters option will be activated
    if (strcmp(argv[ct], "--digits") == 0 || strcmp(argv[ct], "-d") == 0){
      bools.push_back(true); //push true value to the vector of bools in case the user want lower digits in the password
    } else{ bools.push_back(false); } //return false to the vector bools otherwise
    
    //If that verify if the logograms characters option will be activated
    if (strcmp(argv[ct], "--logograms") == 0 || strcmp(argv[ct], "-o") == 0){
      bools.push_back(true); //push true value to the vector of bools in case the user want lower digits in the password
    } else{ bools.push_back(false); } //return false to the vector bools otherwise

    //If that verify if the ponctuation characters option will be activated
    if (strcmp(argv[ct], "--punctuation") == 0 || strcmp(argv[ct], "-p") == 0){
      bools.push_back(true); //push true value to the vector of bools in case the user want lower digits in the password
    } else{ bools.push_back(false); } //return false to the vector bools otherwise

    //If that verify if the quote characters option will be activated
    if (strcmp(argv[ct], "--quotes") == 0 || strcmp(argv[ct], "-q") == 0){
      bools.push_back(true); //push true value to the vector of bools in case the user want lower digits in the password
    } else{ bools.push_back(false); } //return false to the vector bools otherwise

    //If that verify if the slashes characters option will be activated
    if (strcmp(argv[ct], "--slashes") == 0 || strcmp(argv[ct], "-s") == 0){
      bools.push_back(true); //push true value to the vector of bools in case the user want lower digits in the password
    } else{ bools.push_back(false); } //return false to the vector bools otherwise
    
    //If that verify if the math characters option will be activated
    if (strcmp(argv[ct], "--math") == 0 || strcmp(argv[ct], "-m") == 0){
      bools.push_back(true); //push true value to the vector of bools in case the user want lower digits in the password
    } else{ bools.push_back(false); } //return false to the vector bools otherwise

    //If that verify if the braces characters option will be activated
    if (strcmp(argv[ct], "--braces") == 0 || strcmp(argv[ct], "-b") == 0){
      bools.push_back(true); //push true value to the vector of bools in case the user want lower digits in the password
    } else{ bools.push_back(false); } //return false to the vector bools otherwise

    //If that verify if the all group characters option will be activated
    if (strcmp(argv[ct], "--all-groups") == 0 || strcmp(argv[ct], "-a") == 0){
      bools.push_back(true); //push true value to the vector of bools in case the user want lower digits in the password
    } else{ bools.push_back(false); } //return false to the vector bools otherwise

    //If that verify if the user asked for the strenght of the password
    if (strcmp(argv[ct], "--strenght") == 0 || strcmp(argv[ct], "-t") == 0){
      
    }
}
*/