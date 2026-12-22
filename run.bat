C:\testowezadaniainf\mingw64\bin\g++ -c main.cpp Game.cpp GameState.cpp Menu.cpp -I"C:\testowezadaniainf\SFML-3.0.2\include"
C:\testowezadaniainf\mingw64\bin\g++ main.o Game.o Menu.o GameState.o -o sfml-app -L"C:\testowezadaniainf\SFML-3.0.2\lib" -lsfml-graphics -lsfml-window -lsfml-system

@REM  @echo off

@REM  set "MINGW=C:\testowezadaniainf\mingw64"
@REM  set "SFML=C:\testowezadaniainf\SFML-3.0.2"

@REM  set "PATH=%MINGW%\bin;%SFML%\bin;%PATH%"

@REM  "%MINGW%\bin\g++.exe" -c main.cpp -I"%SFML%\include"

@REM  "%MINGW%\bin\g++.exe" main.o -o sfml-app.exe -L"%SFML%\lib" -lsfml-graphics -lsfml-window -lsfml-system

@REM  sfml-app.exe

@REM  pause