#ifndef LOADONCE_ABC
#define LOADONCE_ABC 1
// TODO: add explaintion here

#define FT_DEF(nme, ext, ext_com, usg) { \
  .name=(nme),             \
  .extension=(ext),         \
  .ext_compiled=(ext_com),  \
  .usage=(usg)              \
}

typedef struct FileType{
  const char* name;
  const char* extension;
  const char* ext_compiled;
  const char* usage;

  const bool can_output_without_ext;
} FileType;


// file types
const FileType file_type_list[]={
  // C file
/*
  {.name="C",
   .extension=".c",
   .ext_compiled=".exe",
   .usage="gcc %s -o %s",
   .can_output_without_ext=true},
*/
  FT_DEF("C", ".c", ".exe", "gcc %s -o %s"),

  // C header
  {.name="C Header",
   .extension=".h",
   .ext_compiled=".h.gch",
   .usage="gcc %s -o %s",
   .can_output_without_ext=false},

  // C++ (C plus plus)
  {.name="CPP",
   .extension=".cpp",
   .ext_compiled=".exe",
   .usage="g++ %s -o %s",
   .can_output_without_ext=true}
};

const int file_type_list_count=sizeof(file_type_list)/sizeof(file_type_list[0]);
#endif
