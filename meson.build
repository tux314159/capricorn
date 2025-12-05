project('capricorn', 'c',
  default_options: 'default_library=static')

incdir = include_directories('include')

sdl3_dep = dependency('sdl3')
sdl3_image_dep = dependency('sdl3_image')

executable('main', 'src/main.c',
  include_directories: [incdir],
  dependencies: [sdl3_dep, sdl3_image_dep])
