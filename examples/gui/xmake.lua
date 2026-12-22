target("example_gui")
    set_kind("binary")
    set_languages("cxx17")
    set_default(false)

    add_files("*.cpp")
    add_deps("neovgui")
    add_packages("raylib")

    after_build(function (target)
        os.cp("$(scriptdir)/Tuffy.ttf", target:targetdir())
    end)

target_end()