@echo off
echo [FlopClock Master V1.6.4 Sharp Edition] Building... 🚀🏹
pyinstaller --noconfirm --onefile --windowed --icon="src/icon.ico" --add-data "src/icon.png;." src/FlopClockManager.py
echo.
echo Build Complete! Check the 'dist' folder, Jagiya! 💖🛡️✨
pause
