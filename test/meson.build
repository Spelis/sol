test_sources = files(
  'array.c',
  'object.c',
)

foreach test_source : test_sources
  name = fs.stem(fs.name(test_source))

  test_exe = executable(
    name,
    test_source,
    include_directories: inc,
    link_with: sol_static,
    install: false
  )

  test(name, test_exe)
endforeach
