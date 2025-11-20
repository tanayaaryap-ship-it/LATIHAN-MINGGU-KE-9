cmake_minimum_required(VERSION 4.0)
project(CreateStudentArchive C)

set(CMAKE_C_STANDARD 23)

add_executable(CreateStudentArchive CreateStudentArchive.c
        "ArsipDataKendaraan(2).c")
