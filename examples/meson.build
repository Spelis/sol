examples = files(
  'c99.c',
  'create_arr.c',
  'create_obj.c',
  'formatter.c',
  'hello_arr.c',
  'hello_obj.c',
  'json.c',
  'test_cases.c',
  'test_object.c',
)

foreach example : examples
  name = fs.stem(fs.name(example))

  executable(
    name,
    example,
    include_directories: inc,
    link_with: sol_lib,
    install: false,
  )
endforeach
