@echo off
echo [1/3] Cloning FTXUI...
if not exist ftxui_lib ( 
    git clone --depth 1 https://github.com/ArthurSonzogni/FTXUI ftxui_lib
) else (
    echo   (already exists)
)

echo [2/3] Building FTXUI...
cmake -S ftxui_lib -B ftxui_lib/build -G "MinGW Makefiles" -DFTXUI_BUILD_EXAMPLES=OFF -DFTXUI_BUILD_DOCS=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build ftxui_lib/build -j4
echo   FTXUI built OK

echo [3/3] Compiling project to adaptive_exam.exe...
g++ -std=c++17 ^
  -I./ftxui_lib/include ^
  main_ui.cpp ExamManager.cpp PracticeManager.cpp reviewcll.cpp submission.cpp ^
  -L./ftxui_lib/build ^
  -lftxui-component -lftxui-dom -lftxui-screen ^
  -o adaptive_exam.exe

echo.
echo   Build complete! Run with: adaptive_exam.exe
pause