# Building with CMake and Make:

`cd .\Calc-Interpreter\`
`cmake -S . -B .\build\ -G "Unix Makefiles" `
*remove -G option if want to build with Microslop tools*

`cmake --build build; .\build\calc.exe`
