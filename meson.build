project('capricorn', 'c',
        default_options : ['c_std=c17', 'warning_level=3'],
        version : 'v0.0.1'
)

cc = meson.get_compiler('c')
add_project_arguments(
    cc.get_supported_arguments([
                                   '-Wall',
                                   '-Wextra',
                                   '-Wpedantic',
                                   '-Wno-parentheses',
                                   '-Wno-unused-parameter',
                                   '-Wno-type-limits',
                                   '-Wmissing-field-initializers',
                               ]),
    language : 'c'
)

incdir = include_directories('include')

sdl3_dep = dependency('sdl3', version : '>=3.3.3')
sdl3_image_dep = dependency('sdl3_image')
sdl3_mixer_dep = dependency('sdl3_mixer')

add_project_arguments('-DPROJECT_NAME="capricorn"', language : 'c')
add_project_arguments('-DPROJECT_VERSION="v0.0.1"', language : 'c')

build_dir = meson.project_build_root()
subdir('assets')

executable('main', ['src/main.c', 'src/event_handler.c', 'src/controller.c', 'src/objects/noteobj.c'],
           include_directories : [incdir],
           dependencies : [sdl3_dep, sdl3_image_dep, sdl3_mixer_dep]
)

