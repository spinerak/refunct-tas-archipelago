<img width="764" height="120" alt="image" src="https://github.com/user-attachments/assets/d87c4749-7e0d-488a-bb84-dc73b4329a44" />

This mod is possible because of the amazing work from the [refunct-tas](https://github.com/oberien/refunct-tas) team!

# Refunct for Archipelago

How does it work, what are items and locations?
- You will have to unlock every cluster of platforms (that normally rise by pressing a button).
- You also have to find your abilities to swim, ledge grab, wall kick and jump on jumppads!
- Location checks are making platforms grassy by jumping on 'em (200+ locations).
- Your goal is to collect enough grass and go to the final platform (adjustable via yaml, shown in-game).
- There are now minigames that give extra checks!

### Completely new to Archipelago?
Maybe [this](https://github.com/spinerak/refunct-tas-archipelago/blob/master/AP_HELP.md) helps.

## Here's how to play Refunct in Archipelago.
- You need to own the original game Refunct (via Steam).
- Download the `archipelago-windows.zip` or `archipelago-linux.zip` from the [release](https://github.com/spinerak/refunct-tas-archipelago/releases/latest). Unzip the contents into any folder. (these were previously called `practice-windows` and `practice-linux`)
- **\[Linux only]** Change the launch command for Refunct in Steam to `LD_PRELOAD="/path/to/archipelago-linux/librtil.so:$LD_PRELOAD" %command%` (replace `/path/to/archipelago-linux` with the path to the unpacked `archipelago-linux` folder)
- Do the usual [Archipelago custom games things](https://archipelago.gg/tutorial/Archipelago/setup_en#playing-with-custom-worlds): get your yaml and apworld from the [release](https://github.com/spinerak/refunct-tas-archipelago/releases/latest), generate and host.
- Open Refunct.
- Once it's loaded, double-click `refunct-archipelago.exe` on Windows or `refunct-archipelago` on Linux (note: it may crash, just try again a couple of times, or check troubleshooting at the very bottom) (files were previously called `refunct-tas`).
- After a short lag, you'll see "Press 'm' to open the menu" top-left. 
- There should be some more info on your screen that is good to read. Press 'm' to open the menu.
- Navigate to `Connect` and enter the login info. Example `archipelago.gg`  `38281`  `PlayerName` (you might have to put your name in notepad, copy it and then CTRL-V into the game if you have special characters)
- After closing the menu (escape), you should now see "Archipelago" and the request to start a new game. Open the Refunct menu (escape) and press New Game. Your game will start and you're good to go!

## Other stuff
- Softlocked? Press New Game, your progress is saved.
- Universal Tracker can help you to figure out which platforms are accessible. The mini-map should help!
- You should be able to quit a game and continue it later, just follow the steps again. Minigames do save checks but do not save progress.

## Troubleshooting - crashes on mod launch.
### The basics
- Is Refunct open when you open the mod? We only support the latest version of Refunct via Steam (build id 5753767).
- Please try it 2 or 3 times, sometimes it just crashes.
### Advanced - General
- There are two ways to learn more about the error.
  - Run `debug.bat` (after opening Refunct) and it'll print an error (Windows only).
  - Find the log file at `Users\user\AppData\Local\Temp\refunct-archipelago.log` (previously called `refunct-tas.log`, note that the log file may not exist).
- **`debug.bat` says `"failed to fill whole buffer"`**
  - Do you have Spybot system tray? That program might interfere with Refunct.
- **Log file ends with `Got code` or `Getting thread handles`**
  - You might have older graphics drivers.
  - You could try to update your graphics driver (this helped many times).
  - Or: right-click the game on steam and add this as launch option: `cmd /C "set WGPU_BACKEND=gles&& %command%"`
- **`debug.bat` says `An established connection was aborted` and the log file says `TcpError`.**
  - You might have older graphics drivers, please update them.
- **`debug.bat` says `ParseIntError { kind: InvalidDigit }`**
  - Refunct probably has multiple processes open (some kind of overlay)?
  - Please run Refunct, then open a cmd, and run `powershell -NoProfile -Command "Get-Process -Name 'Refunct-Win32-Shipping'"`. If it shows two or more lines, then this does seem to be the case.
  - Try to kill **one** of the processes (try the one with the lowest handles/cpu first) using `taskkill /Pid 8132` where `8132` is the ID. If Refunct doesn't crash, you got the correct one
  - If it says you don't have permission, run cmd as admin (type cmd in search, right click run, as administrator). If it says the process can only be force-crashed, add `/f` add the end of the taskkill command.
  - Now try to run the mod again.
  - If it only shows one process, perhaps Windows doesn't trust the process, you can run this line in powershell: `Set-ExecutionPolicy -Scope CurrentUser -ExecutionPolicy RemoteSigned`
### Advanced - Linux
- **IO error: no native root CA certificates found** 
  - not the nicest fix, but you can adde SSL_CERT_FILE=/etc/ssl/certs/ca-certificates.crt to launch options
- **On Steam Deck: `debug.bat` says `CantConnectToRtil`.**
  - In compatibility, try if legacy mode works.
- **`debug.bat` says `thread 'main' panicked at 'called Result::unwrap()'...`**
  - Make sure that you configured `LD_PRELOAD` correctly.
- **Vanilla doesn't launch either**, and the logs contain "Fatal glibc error: malloc.c:2371 (sysmalloc): assertion failed"
  - Possible workaround: install a malloc replacement library, such as `apt install libmimalloc3`, and add it to the launch options:
    `LD_PRELOAD="/usr/lib/x86_64-linux-gnu/libmimalloc.so.3.2:/path/to/archipelago-linux/librtil.so" %command%`

## Troubleshooting - crashes while connected to AP
- If the game randomly crashes while playing, and the log doesn't say anything...
  - **NEW** We are aware of issues when playing on 4K resolution. If possible play on a lower resolution for now...
  - Using an external hard drive? Please try to put both Refunct installation and the mod on your (default) C drive.
  - Above doesn't work? A wild guess is you could add this to Steam launch arguments: `cmd /V /C "set WGPU_BACKEND=gles&& %command%"`
    
## Stay calm and don't panic
Feel free to ask in [the discord](http://discord.gg/archipelago) (in the Refunct channel, if you have trouble finding it, honestly just search for "Refunct" and it'll probably pop up). 

We will probably ask for your operating system and the error messages you got, and how/when it crashes.
  
## Building
If you want to build the project yourself, follow the steps from the original [refunct-tas](https://github.com/oberien/refunct-tas) project.
- For Windows: you might need to install "NASM - The Netwide Assembler" and add it to your PATH.

## Refunct TaS Tool
This tool is derived from https://github.com/oberien/refunct-tas.
There is a readme there too.

<img width="605" height="135" alt="image" src="https://github.com/user-attachments/assets/00b79792-a3a0-4585-9152-952a5c39c78c" />
