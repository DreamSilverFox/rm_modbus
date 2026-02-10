add_rules("mode.debug", "mode.release")

add_rules("plugin.compile_commands.autoupdate", {outputdir = "./"})
set_languages("c23", "cxx23")

target("rm_modbus")
    set_kind("binary")
    add_files("src/*.cpp", "examples/*.cpp")
    add_includedirs("inc")
