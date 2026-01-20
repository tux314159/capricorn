project('sdl3_image', 'c',
  version: '3.2.4')

img_deps = [
  dependency('sdl3', version: '>=3.2.4'),
]

img_args = ['-DLOAD_PNG', '-DLOAD_JPEG', '-DUSE_STBIMAGE']

if host_machine.system() == 'darwin'
  add_languages('objc', native: false)
  framework_modules = [
    'Foundation',
    'ImageIO',
    'CoreGraphics',
    'CoreServices',
  ]
  if host_machine.subsystem() == 'ios' or host_machine.subsystem() == 'tvos'
    framework_modules += 'UIKit'
  endif
  img_deps += dependency(
    'appleframeworks',
    modules: framework_modules,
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
