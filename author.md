# Introduction

<!-- TODO -->

Breve descrição do projeto.

# Author(s)

Haniel Lucas Machado Rocha: `hani.lucas70@gmail.com`

Theo Henrique da Silva Borges: `theo123b@gmail.com`

# Problems found or limitations

## Problems found

### To check if all the characters of argv[ct] were digits
dps traduz e escreve direito

In the `validate_arguments` function, inside the `for` loop that iterates through the command line to apply the conditions for passwords, when we go to set up the `if` statement that checks the password length, Theo placed the command:

```cpp
run_options.pass_length = std::stoul(argv[ct + 1]);
```

`run_options` is a variable of the `RunningOptions` struct, and `pass_length` is a field in this structure that represents the password length.

This command will define the password length as the string inside `argv[ct + 1]` converted to an `unsigned int`. However, it is missing a check to verify if the input after `--len` is a number. To do this, Haniel tried:

```cpp
if (++ct > argc || !isdigit(argv[++ct]))
```

But this causes an error in the second condition because it says that `argument of type 'char *' is incompatible with parameter of type 'int'`.

One attempted solution was to use `if (++ct > argc || !isdigit(argv[++ct][0]))` so that it only looks at the first digit. This made the error disappear, but it allowed the user to type something like `1ab`, which would be interpreted as a number, even though clearly it isn't.

The solution used is in the code.

Lista aqui os problemas encontrados (se houve algum) e as
possíveis limitações do programa.

# Trivia

n sei se vou manter

When I used `all_of` for the first time in the program, suddenly the `graal` project made sense, and I thought it was really cool to see in practice how it worked.

# Grading

<!-- TODO -->

Preencha os itens que você implementou, indicando qual a nota esperada para cada item.

| Item                                             | Valor máximo | Valor esperado |
| ------------------------------------------------ | :----------: | :------------: |
| Interface de acordo com o especificado           |      20      |                |
| Seleciona caracteres dos grupos adequadamente    |      15      |                |
| Apresenta a tela de ajuda quando solicitado      |      5       |                |
| Trata os erros de entrada corretamente           |      12      |                |
| Avalia a qualidade da senha com 5 categorias     |      10      |                |
| Implementa os 9 grupos de caracteres solicitados |      18      |                |
| Utiliza corretamente a aleatoriedade             |      10      |                |

# Compiling and Runnig

<!-- TODO -->

Indique aqui como compilar e executar seu programa.
