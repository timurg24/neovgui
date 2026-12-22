target("example_gui")
    set_kind("binary")
    set_languages("c++17")
    set_default(false)

    add_files("*.cpp")
    add_deps("neovgui")
    add_packages("raylib")