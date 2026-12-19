#ifndef GUCEF_OGRENEXT_OGREMESHTOOLINCLUDEROOT_H
#define GUCEF_OGRENEXT_OGREMESHTOOLINCLUDEROOT_H

/* DV edit: added file, not part of upstream.
   The sources of MeshTool include its headers as "XML/tinyxml.h", with the folder include of the module on the include
   path (upstream: include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/include )). The project generator puts a folder on
   the include path of a module only when a header file is directly in it, and the folder include holds only the folder
   XML. This header, which nothing includes, is that header file. */

#endif /* GUCEF_OGRENEXT_OGREMESHTOOLINCLUDEROOT_H ? */
