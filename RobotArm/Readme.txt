cl /EHsc /nologo /I include `
   src\main.c src\xbox.c src\serial.c `
   /Fe:build\robot_controller.exe `
   Xinput.lib User32.lib