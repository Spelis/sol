project(
  'sol',
  ['c', 'cpp'],
  version: '1.1.0',
  default_options: [
    'c_std=c11',
    'warning_level=3',
  ],
)

sources = files(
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

sol_shared = shared_library('sol', sources, include_directories: inc, install: true)
sol_static = static_library('sol', sources, include_directories: inc, install: true)

install_headers('src/sol.h')

pkg = import('pkgconfig')

pkg.generate(
  sol_shared,
  name: 'sol',
  description: 'SOL serialization library',
  version: meson.project_version(),
  subdirs: '.',
)

fs = import('fs')

examples = files(
  'examples/c99.c',
  'examples/create_arr.c',
  'examples/create_obj.c',
  'examples/formatter.c',
  'examples/hello_arr.c',
  'examples/hello_obj.c',
  'examples/json.c',
  'examples/test_cases.c',
  'examples/test_object.c',
)

foreach example : examples
  name = fs.stem(fs.name(example))

  executable(
    'ex_' + name,
    example,
    include_directories: inc,
    link_with: sol_static,
    install: false,
  )
endforeach
