@echo off
echo [FlopClock Master V1.6.5 Pointed Sharp Edition] Building... ⚔️🗡️✨
python -m PyInstaller --noconfirm --onefile --windowed --icon="src/icon.ico" --add-data "src/icon.png;." src/FlopClockManager.py
echo.
echo Build Complete! Pointed Needle Design V1.6.5 is ready, Jagiya! 💖🛡️✨
pause
