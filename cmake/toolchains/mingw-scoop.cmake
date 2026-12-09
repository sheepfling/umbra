if(NOT WIN32)
  message(FATAL_ERROR "The mingw-scoop toolchain is for native Windows builds only.")
endif()

set(_umbra_scoop_root "$ENV{SCOOP}")
if(_umbra_scoop_root STREQUAL "")
  set(_umbra_scoop_root "$ENV{USERPROFILE}/scoop")
endif()

set(_umbra_mingw_bin "$ENV{UMBRA_MINGW_BIN}")
if(_umbra_mingw_bin STREQUAL "")
  set(_umbra_mingw_bin "${_umbra_scoop_root}/apps/gcc/current/bin")
endif()
set(CMAKE_C_COMPILER "${_umbra_mingw_bin}/gcc.exe" CACHE FILEPATH "MinGW C compiler")
set(CMAKE_CXX_COMPILER "${_umbra_mingw_bin}/g++.exe" CACHE FILEPATH "MinGW C++ compiler")
if(NOT DEFINED CMAKE_RC_COMPILER OR CMAKE_RC_COMPILER STREQUAL "windres")
  set(CMAKE_RC_COMPILER
    "${_umbra_mingw_bin}/windres.exe"
    CACHE FILEPATH "MinGW resource compiler" FORCE
  )
endif()
set(CMAKE_AR "${_umbra_mingw_bin}/ar.exe" CACHE FILEPATH "MinGW archiver")
set(CMAKE_RANLIB "${_umbra_mingw_bin}/ranlib.exe" CACHE FILEPATH "MinGW archive indexer")

if(NOT EXISTS "${CMAKE_C_COMPILER}" OR
   NOT EXISTS "${CMAKE_CXX_COMPILER}" OR
   NOT EXISTS "${CMAKE_RC_COMPILER}" OR
   NOT EXISTS "${CMAKE_AR}" OR
   NOT EXISTS "${CMAKE_RANLIB}")
  message(FATAL_ERROR
    "Required MinGW tools were not found under '${_umbra_mingw_bin}'. "
    "Install Scoop GCC or set UMBRA_MINGW_BIN to a complete MinGW bin directory."
  )
endif()

unset(_umbra_scoop_root)
unset(_umbra_mingw_bin)
