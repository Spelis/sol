project(
  'sol',
  ['c', 'cpp'],
  version: '1.4.0',
  default_options: [
    'c_std=c11',
    'cpp_std=c++11',
    'warning_level=3',
  ],
)

sources = files(
  'src/enum.c',
  'src/error.c',
  'src/format/format.c',
  'src/format/text.c',
  'src/format/writer.c',
  'src/lexer/helpers.c',
  'src/lexer/lexer.c',
  'src/lexer/numbers.c',
  'src/parser/array.c',
  'src/parser/helpers.c',
  'src/parser/object.c',
  'src/parser/parser.c',
  'src/value/array.c',
  'src/value/copy.c',
  'src/value/free.c',
  'src/value/get.c',
  'src/value/memory.c',
  'src/value/new.c',
  'src/value/object.c',
  'src/value/set.c',
)

inc = include_directories('src')
cc = meson.get_compiler('c')
math = cc.find_library('m', required: true)

sol_lib = both_libraries(
  'sol',
  sources,
  include_directories: inc,
  dependencies: [math],
  version: meson.project_version(),
  soversion: '4',
  install: true,
)

install_headers('src/sol.h', 'src/sol.hpp')

pkg = import('pkgconfig')

pkg.generate(
  sol_lib,
  name: 'sol',
  description: 'SOL serialization library',
  version: meson.project_version(),
  subdirs: '.',
)

fs = import('fs')

subdir('examples')
subdir('test')
