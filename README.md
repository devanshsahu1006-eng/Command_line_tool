# Command_line_tool
A simple command line tool in C

## Features
 
- Interactive prompt
- Calculator: addition, subtraction, multiplication and division
- Built-in help with `calc --help`
 

## Project Structure
```line
.
├── includes
│   ├── calc_help.h
│   ├── calc_operation.h
│   └── tools.h
├── LICENSE
├── README.md
└── src
    ├── includes
    │   ├── calc_help.h
    │   ├── calc_operation.h
    │   └── tools.h
    └── main.c

4 directories, 9 files
```
## Requirements
 
- GCC or another C compiler

## Limitations
 
- Values are stored as `float`, so large or highly precise numbers are rounded.
- Quoted arguments are not supported; input is split on whitespace.


  
