@echo off
gcc -std=c11 -Wall -Wextra -O2 backend\main.c backend\server.c backend\huffman.c -o huffman_server.exe -lws2_32
if errorlevel 1 pause & exit /b 1
echo Build successful. Run huffman_server.exe
pause
