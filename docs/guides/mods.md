# Formatting Your Mod
This guide will show you how to format your already existing mod to work with the mod loader.

## Folder structure
You can either create a folder with the contents of your mod in the root mods folder, or if you want to use lua and plugins you'll want to use a manifest file.
<br><br>

This directory tree is an example of how you can format your mod for a manifest file. But it's all customizable so do whatever you want just specify it in the manifest.
```
mod
├── manifest.xml
├── content
│   └── ... modded files
├── plugins
│   └── plugin.dll
└── lua
    ├── game
    │   └── ... game scripts
    └── vint
        └── ... vint scripts
```

## Manifest
Based off of the tree above the manifest would look like this:
```xml
<Mod>
    <Name>ModName</Name>
    <Description>Description</Description>
    <Version>0.0.1</Version>
    <Directories>
        <Directory type="replace">content</Directory>
        <Directory type="plugin">plugins</Directory>
        <Directory type="lua" state="game">lua/game</Directory>
        <Directory Type="lua" State="interface">lua/vint</Directory>
    </Directories>
</Mod>
```
