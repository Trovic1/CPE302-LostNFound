@echo off
echo.
echo Compiling Lost and Found Application...
echo This may take a few seconds...
g++ -std=c++11 -Wall main.cpp MatcherSystem.cpp -lws2_32 -o LostAndFound.exe

if %ERRORLEVEL% equ 0 (
    echo.
    echo Compilation successful! 
    echo Run '.\LostAndFound.exe' to start the application!
) else (
    echo.
    echo Compilation failed. Please check the errors above.
)
