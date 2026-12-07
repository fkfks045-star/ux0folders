cmake_minimum_required(VERSION 3.10)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  if(DEFINED ENV{VITASDK})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain file")
  else()
    message(FATAL_ERROR "Задай переменную окружения VITASDK (путь к VitaSDK).")
  endif()
endif()

project(ux0folders C)
include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wl,-q -Wall -O2 -std=gnu99")

add_executable(ux0folders main.c)
set_target_properties(ux0folders PROPERTIES LINK_FLAGS "-nostdlib")
target_link_libraries(ux0folders
  SceIofilemgrForDriver_stub
  SceThreadmgrForDriver_stub
)

vita_create_self(ux0folders.skprx ux0folders CONFIG exports.yml UNSAFE)
