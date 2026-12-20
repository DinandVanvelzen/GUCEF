#-------------------------------------------------------------------
# This file is part of the CMake build system for GUCEF
#     (Galaxy Unlimited Framework)
# For the latest info, see http://www.VanvelzenSoftware.com/
#
# The contents of this file are placed in the public domain. Feel
# free to make use of it in any way you like.
#-------------------------------------------------------------------

# Run at build time by GUCEF_deploy_data_files() of GUCEFConfigTargets.cmake: makes the data output dir of a module the same
# as its data dir. A file that the module does not have is deleted from it: a module that loads every file of a dir would
# load the file of an earlier build beside the one that replaced it.
#   cmake -DDATA_DIR=<data dir of the module> -DOUTPUT_DIR=<data output dir of the module> -P GUCEFDeployDataFiles.cmake

if (NOT DATA_DIR OR NOT OUTPUT_DIR OR NOT IS_DIRECTORY "${DATA_DIR}")
  message(FATAL_ERROR "GUCEFDeployDataFiles needs DATA_DIR (\"${DATA_DIR}\"), an existing dir, and OUTPUT_DIR (\"${OUTPUT_DIR}\")")
endif ()

file(GLOB_RECURSE _deployedFiles RELATIVE "${OUTPUT_DIR}" LIST_DIRECTORIES false "${OUTPUT_DIR}/*")
foreach (_deployedFile IN LISTS _deployedFiles)
  if (NOT EXISTS "${DATA_DIR}/${_deployedFile}")
    message(STATUS "Deleting ${OUTPUT_DIR}/${_deployedFile}: the module does not have it")
    file(REMOVE "${OUTPUT_DIR}/${_deployedFile}")
  endif ()
endforeach ()

execute_process(COMMAND "${CMAKE_COMMAND}" -E copy_directory "${DATA_DIR}" "${OUTPUT_DIR}" RESULT_VARIABLE _copyResult)
if (NOT _copyResult EQUAL 0)
  message(FATAL_ERROR "Cannot copy the data files of ${DATA_DIR} to ${OUTPUT_DIR}")
endif ()
