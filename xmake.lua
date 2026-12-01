add_rules("mode.debug", "mode.release", "plugin.compile_commands.autoupdate")


add_requires("glfw3"  ,{system = true})
add_requires("opengl" ,{system = true})




target("stylix")
    add_packages("glfw3", "opengl")

    add_includedirs(
        "extern/imgui",
        "extern/imgui_backend",
        "extern/imgui_extensions",
        "extern/imgui_extensions/imgui_fd",
        "extern/"
    )

    add_files(
        "src/*.cpp",
        "extern/imgui/*.cpp",
        "extern/imgui_backend/*.cpp",
        "extern/imgui_extensions/*.cpp",
        "extern/imgui_extensions/imgui_fd/*.cpp"
    )