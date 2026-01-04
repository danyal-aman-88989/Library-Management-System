@echo off
REM ============================================================================
REM FILE: src/book_management/build_and_run.bat
REM DEVELOPER: Talha Khan
REM DESCRIPTION: Simple Windows batch script to build and run tests
REM ============================================================================

echo.
echo ================================================================
echo   Building Book Management Module...
echo ================================================================
echo.

REM Compile the code
g++ -std=c++11 -Wall -g BookBST.cpp BookTest.cpp -o booktest.exe

REM Check if compilation was successful
if %ERRORLEVEL% EQU 0 (
    echo.
    echo ================================================================
    echo   Build Successful!
    echo ================================================================
    echo.
    echo Running tests...
    echo.
    
    REM Run the test executable
    booktest.exe
    
    echo.
    echo ================================================================
    echo   Tests Complete!
    echo ================================================================
    echo.
) else (
    echo.
    echo ================================================================
    echo   Build Failed! Please check errors above.
    echo ================================================================
    echo.
    echo Common issues:
    echo   1. g++ not installed - Install MinGW
    echo   2. Not in correct directory - cd to book_management folder
    echo   3. Files missing - Check all .h and .cpp files exist
    echo.
)

pause