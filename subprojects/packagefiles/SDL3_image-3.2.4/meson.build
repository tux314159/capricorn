project('sdl3_image', 'c',
  version: '3.2.4')

img_deps = dependency('sdl3', version: '>=3.2.4')

img_args = ['-DLOAD_PNG', '-DLOAD_JPEG', '-DUSE_STBIMAGE']

if host_machine.system == 'darwin'
  add_languages('objc', native: true)
  img_deps += dependency(
    'appleframeworks',
    modules: [
      'Foundation',
      'ImageIO',
      'UIKit',
    ]
  )
endif

subdir('src')
img_lib = library('sdl3_image',
  img_src,
  c_args: img_args,
  include_directories: 'include',
  dependencies: img_deps)

sdl3_image_dep = declare_dependency(include_directories: 'include',
  link_with: img_lib)
