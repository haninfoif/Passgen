### COMANDO DO VALGRIND PRA VERIFICAR SE TEM VAZAMENTO DE MEMORIA:

Primeiro, compila:

`g++ -g -o passgen main.cpp`

e dps manda o seguinte comando:

`valgrind --leak-check=full ./passgen`