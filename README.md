# Vaccine Manager

A terminal-based vaccinate manager.

This was a project made for the IAED (Introdução aos Algoritmos e Estruturas de Dados / Introduction to Data Structures and Algorithms) class at IST.

## How to use

| Comando | Acção |
|:---:|:---|
| __q__ | quit the program |
| __c__ | create a new batch of vaccines |
| __l__ | list available vaccines |
| __a__ | apply a dose of a vaccine to a user |
| __r__ | remove availability for a vaccine |
| __d__ | delete the registry of vaccinations for a vaccine |
| __u__ | list all vaccinations of a user |
| __t__ | advance the simulated time |

### Commands:

* __q__ - quit the program:
    * Input format: `q`
    * Output format: nothing

* __c__ - create a new batch of vaccines:
    * Input format: `c <batch> <day>-<month>-<year> <number-of-doses> <vaccine-name>`
    * Output format: `<batch>`

* __l__ - list available vaccines:
    * Input format: `l [<vaccine-name> { <vaccine-name> } ]`
    * Output format: `<vaccine-name> <batch> <day>-<month>-<year> <number-of-available-doses> <number-of-applications>`

* __a__ - apply a dose of a vaccine to a user:
    * Input format: `a <user-name> <vaccine-name>`
    * Output format: `<batch>`

* __r__ - remove availability for a vaccine:
    * Input format: `r <batch>`
    * Output format: `<number-of-used-doses>`

* __d__ - delete the registry of vaccinations for a vaccine:
    * Input format: `d <user-name> [ <date-of-application> [ <batch> ]]`
    * Output format: `<number-of-removed-applications>`

* __u__ - list all vaccinations of a user:
    * Input format: `u [<user-name>]`
    * Output format: `<user-name> <batch> <day>-<month>-<year>`

* __t__ - advance the simulated time:
    * Input format: `t [<day>-<month>-<year>]`
    * Output format: `<day>-<month>-<year>`



## Run

To compile and run the program in the intended language:

```bash
gcc -O3 -Wall -Wextra -Werror -Wno-unused-result -o project src/*.c
./project
./project pt
```


To run the tests, making sure to keep the tests in their own folder:
```bash
unzip public-tests.zip
cd public-tests
make
```