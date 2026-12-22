set_project("neovgui")
set_languages("cxx17")

add_rules("mode.debug", "mode.release")

add_requires("raylib", "freetype")

add_rules("plugin.compile_commands.autoupdate", {
    outputdir = ".vscode"
})

target("neovgui")
    set_kind("static")

    -- Core
    if os.isdir(path.join(os.scriptdir(), "core")) then
        add_files("core/*.cpp")
        add_includedirs("core", {public = true})
    else
        add_files("*.cpp")
    end

    -- Controls
    add_files("controls/*.cpp")

    -- Common platform code
    add_files("platform/common/*.cpp")

    -- Native platform code
    if is_plat("windows") then
        add_files("platform/win32/*.cpp")
        add_syslinks("gdi32", {public = true})
    else
        add_files("platform/posix/*.cpp")
        add_cxxflags("-fPIC")
    end

    -- FreeType font backend
    if os.isdir(path.join(os.scriptdir(), "platform/freetype")) then
        add_files("platform/freetype/*.cpp")
        add_includedirs("platform/freetype")
    end

    -- Raylib rendering backend
    if os.isdir(path.join(os.scriptdir(), "platform/raylib")) then
        add_files("platform/raylib/*.cpp")
        add_includedirs("platform/raylib", {public = true})
    end

    -- Dependencies
    add_includedirs(".", {public = true})
    add_packages("raylib", "freetype", {public = true})

target_end()

-- Examples
includes("examples/gui")