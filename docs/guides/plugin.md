# Creating A Plugin
This guide goes over the creation and use of plugins.

## Setting up your mod
First you'll want to setup the mod directory.
<br><br>
Create a folder then add a `manifest.xml` file to it and insert the information you want your plugin to have.
```xml
<Mod>
    <Name>Example</Name>
    <Description>This mod is a simple plugin example.</Description>
    <Version>0.1.0</Version>
    <Directories>
        <Directory type="plugin">plugins</Directory>
    </Directories>
</Mod>
```
Remember that the name that you use in the xml is the name used in cross-communication.

## Setting up your environment
If you want a console to view what you print set the `-debug` flag in your launch options.
[!launch_options](../assets/guide/launch_options.png)
<br><br>
Download the `plugin.hpp` header from the [release page](https://github.com/ch0nker/SR.ModLoader/releases) and put it in your include directory.
<br><br>
If you know how to create a DLL skip to [Plugin Metadata](#plugin-metadata).
<br><br>
For this guide I'll be using xmake, I'd recommend using it if you don't know how to create a DLL.
<br><br>
Create an `xmake.lua` file in the base of your project like this:
```xmake
add_rules("mode.debug", "mode.release")
add_rules("plugin.compile_commands.autoupdate", {outputdir = "build"})

if is_plat("linux") then
    set_plat("mingw")
end

set_languages("c++20")

set_targetdir("$(builddir)/bin")

target("PluginExample")

    set_kind("shared")

    add_includedirs("include")
    add_headerfiles("include/**.h*")

    add_files("src/**.mpp")
    add_files("src/**.ixx")
    add_files("src/**.c*")

    set_prefixname("")

    if is_plat("linux") then
        add_cxxflags("-stdlib=libc++", {force = true})
        add_shflags("-static", "-stdlib=libc++", {force = true})
    end
```
Then recreate this folder tree so the xmake can actually build:
```
project
├── xmake.lua
├── src
│   └── ... cpp files
└── include
    └── ... header files
```

## Plugin Metadata
For your plugin to actually be recognized by the loader you'll want to export the metadata via the PluginMetadata struct
```cpp
#include <cstdlib>
#include <iostream>
#include <windows.h>

#include "plugin.hpp"

int main() {
    std::cout << "Hello, World!\n";
}

extern "C" PluginMetadata __declspec(dllexport) metadata = {
    "Example Plugin", "0.0.1",
    main, nullptr,
    nullptr, PLUGIN_VERSION, nullptr
};
```

## Plugin Communication
To communicate with other plugins you'll want to get the name from their manifest file, in the example below we'll be using the name I put in the xml above to send a message to yourself.
```cpp
#include <cstdlib>
#include <iostream>
#include <windows.h>

#include "plugin.hpp"

int on_event(void* buf, size_t size) {
    char* txt = reinterpret_cast<char*>(buf);

    std::cout << txt << std::endl;

    return EXIT_SUCCESS;
}

int main();

extern "C" PluginMetadata __declspec(dllexport) metadata = {
    "Example Plugin", "0.0.1",
    main, on_event,
    nullptr, PLUGIN_VERSION, nullptr
};

int main() {
    metadata.call_event("Example", (void*)"Hello, World!", 0);
    return EXIT_SUCCESS;
}
```

## Packaging
After you build your DLL you'll want to place it within the directory that your xml file declares as a plugin type.
