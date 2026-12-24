# Calc-interpreter
This is an interpreter that can evaluate given infinix math expressions and print them out.
Inspired by CoreDumped's youtube video on Pratt Parsing.

## Building


`cd .\Calc-Interpreter\`

`mkdir build`

`cmake -S . -B .\build\ -G "Unix Makefiles" `

*remove -G option if want to build with Microslop tools*

`cmake --build build; .\build\calc.exe`

## Usage
So far it can parse only infix expressions and there is no support for paranthesis
so an expression `10 /  -( - 100 - 10 )` won't evaluate.

So only something like `32 + 110 * 11 / 22 - 2` works.
