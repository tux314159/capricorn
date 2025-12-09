project('sdl3_mixer', 'c',
  version: '207b0')

sdl_dep = dependency('sdl3', version: '>=3.2.4')

img_args = ['-DLOAD_PNG', '-DLOAD_JPEG', '-DUSE_STBIMAGE']

subdir('src')
img_lib = library('sdl3_image',
  img_src,
  c_args: img_args,
  include_directories: 'include',
  dependencies: [sdl_dep])

sdl3_image_dep = declare_dependency(include_directories: 'include',
  link_with: img_lib)
