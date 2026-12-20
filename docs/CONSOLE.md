# Console commands

This file gives the commands that you can type into the console of the
game: the commands of the engine, the commands of the game and the
commands of the modern build. The variables (`Name value`) are in
[`VARIABLES.md`](VARIABLES.md). The console of the modern build is item
M-25 of [`MODERN.md`](MODERN.md).

The names of commands and variables are not case-sensitive. Spaces
separate the arguments. Put quotes around an argument that has spaces.

## Opening the console

| Build | How |
|---|---|
| Retail and legacy | The player cannot open a console: the ~ key does nothing. The engine has a console, but the client shells never show it. You can give commands on the command line (`+Name value`) and in `autoexec.cfg`. |
| Modern | The `ToggleConsole` control (Customize Controls, "Console"; by default the key to the left of 1) or Shift+Esc opens the console over the top half of the screen. Esc or the control closes it. It opens in single player only. It does not open during a loading screen, in Customize Controls, in a dialogue, or while the chat line, an edit box or a message box is open. In play, it pauses the game. Up and Down give the lines that you typed before. Page Up, Page Down, Home and End move through the output (512 lines). |

When you push Enter in the modern console:

1. If the line is a cheat code, the cheat runs.
2. If not, the client runs the line as a console command.
3. If the first word is not a command of the client (thus a variable, or
   a command of the server), the client also sends the line to the
   server. The server runs it only from the local player (the player in
   single player, or the player who hosts).

## 1. Engine commands

The client of the engine has these commands (`ccclient.cpp`):
`AddAction`, `Bind`, `BlastServer`, `ClearHistory`, `ConsoleHistory`,
`EnableDevice`, `EnvMap`, `Exec`, `HeapCompact`, `ListCommands`,
`ListInputDevices`, `ModelAdd`, `ModelDirAdd`, `MoveConsole`, `quit`,
`RangeBind`, `RangeScale`, `RCom`, `ReadHistory`, `RebindLightmaps`,
`RebindTextures`, `RenderCommand`, `ResizeScreen`, `RestartConsole`,
`RestartRender`, `Scale`, `serv`, `Set`, `ShowTicks`, `SSFile`,
`TimeDemo`, `UnBind`, `UpdateServer`, `World`, `WMAmbient`,
`WriteHistory`.

These are the commands that you will use most:

| Command | Arguments | What it does |
|---|---|---|
| `quit` | | Stops the game. |
| `World` | `<name>` | Starts a game on a world. |
| `serv` | `<command ...>` | Runs the rest of the line on the console of the server. |
| `Exec` | `<file>` | Runs a file of console commands. |
| `Set` | | Prints each console variable of the client and its value. |
| `ListCommands` | | Prints the commands of the engine. |
| `Bind`, `UnBind` | `<device> <trigger> ...` | Binds a key or button to actions, or removes the binding. |

## 2. Game commands

The client shells of the two games register these console programs
(`GameClientShell.cpp`): `Cheat`, `Connect`, `ExitLevel`, `FragSelf`,
`GameTime`, `InitSound`, `LeakFile`, `List`, `Music`, `PlayDemo`,
`Record`, `ReloadFX`, `ReloadSurfaces`, `ReloadWeapons`, `Trigger`.

Primal Hunt also registers `cam`, `god`, `heal`, `kfa`, `morph`,
`noclip` and `svar`. These are short forms of the multiplayer cheats (for
example, `god` is `mpcanthurtme` and `heal` is `mpdoctordoctor`), and
`svar` sets a console variable of the server.

## 3. Modern-build commands

| Command | Arguments | What it does |
|---|---|---|
| `Help` | | Lists the programs of the game and the commands of the engine, sorted. |
| `Cheats` | | Lists the cheat codes and what each code does. |
| `GetPos` | | Prints the position of the player as `SetPos x y z`. |
| `SetPos` | `<x> <y> <z>` | Moves the player to the position. Single player only. |

## 4. Cheat codes

The console program `Cheat <code>` runs a cheat code. In the modern
build, you can also type the code alone in the console. `Cheats` lists
the codes.
