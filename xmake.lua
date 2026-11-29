add_rules("mode.debug", "mode.release")
add_rules("plugin.compile_commands.autoupdate", {outputdir = "build"})

if is_plat("linux") then
    set_plat("mingw")
end

set_languages("c++20")

set_targetdir("$(builddir)/bin")

add_requires("minhook", "lua 5.1.5")
add_requires("pugixml", {configs = {shared = false}})

target("SR.ModLoader")
    add_packages("minhook", "lua", "pugixml")

    set_kind("shared")

    add_includedirs("include")
    add_headerfiles("include/**.h*")

    add_files("src/**.mpp")
    add_files("src/**.ixx")
    add_files("src/**.c*")

    set_prefixname("")
    set_extension(".asi")

    if is_plat("linux") then
        add_cxxflags("-stdlib=libc++", {force = true})
        add_shflags("-static", "-stdlib=libc++", {force = true})
    end
