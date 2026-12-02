# Saints Row Mod Loader
A plugin and mod loader for some saints row games.

## Installation
1. Download an ASI loader that uses dinput8 like [this](https://github.com/ThirteenAG/Ultimate-ASI-Loader/releases) (make sure it's the Win64 version) and put it in the root of your game folder.
2. Download the ASI file from the releases page and put it next to the ASI loader.

## Compatible Games
- Saints Row The Third Remastered
- Saints Row IV: Re-elected

## Features
- Compartmentalized Mods: Keep mods in seperate folders.
- Plugin Loader: Load plugin DLLs with functions meant for communication between plugins.
- Lua Loader: Load custom vint and game scripts.

## Guides
- [How to install a mod](docs/guides/install_mod.md)
- [How to format a mod](docs/guides/mods.md)
- [Creating a plugin DLL](docs/guides/plugin.md)

## Todo
- [ ] Implement ImGui
- [x] Expose lua states to plugins. See [lua service](./docs/plugin/services/lua.md).
