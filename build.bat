@echo off
rem Builds NavISB on Windows. Needs raylib installed in C:\raylib (see README.txt).
cd /d "%~dp0"
set RAYLIB=C:\raylib\raylib\src
set PATH=C:\raylib\w64devkit\bin;%PATH%

rem The folders that hold the code
set INCLUDES=-I SharedCore -I Module1_SearchSort -I Module2_RouteFinder -I Module3_DirectoryNetwork
set MODULES=SharedCore\Data.cpp Module1_SearchSort\SearchSort.cpp Module2_RouteFinder\RouteFinder.cpp Module3_DirectoryNetwork\DirectoryNetwork.cpp

echo Building the map version (NavISB.exe) ...
g++ SharedCore\main.cpp %MODULES% %INCLUDES% -o NavISB.exe -I %RAYLIB% -L %RAYLIB% -static -lraylib -lopengl32 -lgdi32 -lwinmm -mwindows

echo Building the console version (NavISB_console.exe) ...
g++ Console\console.cpp %MODULES% %INCLUDES% -o NavISB_console.exe

echo Done. Run NavISB.exe from this folder.
pause
