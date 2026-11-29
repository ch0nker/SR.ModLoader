# Formatting Your Mod
This guide will show you how to format your already existing mod to work with the mod loader.

## Folder structure
You can either make a folder with the contents of your mod or you can have a folder that uses a manifest file to enable plugins and lua files.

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
