test_sources = files(
  'array.c',
  'case_invalid.c',
  'case_valid.c',
  'objcpp.cpp',
  'object.c',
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
