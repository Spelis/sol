test_sources = files(
  'array.c',
  'object-cpp.cpp',
  'object.c',
  'test_invalid.cpp',
  'test_valid.cpp',
)

foreach test_source : test_sources
  name = fs.stem(fs.name(test_source))

  test_exe = executable(
    name,
    test_source,
    include_directories: inc,
    link_with: sol_lib,
    install: false,
  )

  test(name, test_exe)
endforeach
