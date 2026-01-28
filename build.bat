@echo off
echo Building SDL2 main

g++ -Wall -Wextra Game.cpp Food.cpp Snake.cpp Block.cpp  -o app ^
 -IC:\SDL2\include ^
 -LC:\SDL2\lib ^
 -lmingw32 -lSDL2main -lSDL2

echo Build successful. Running app...
echo.
app

pause
