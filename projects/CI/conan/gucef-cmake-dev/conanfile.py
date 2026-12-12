# Conan 2 recipe of gucef-cmake-dev: the build files the CMake packages of the GUCEF modules need (CMake modules, generator
# templates and the common headers), under share/gucef. A build that uses the packages of the modules needs no GUCEF
# checkout when it has this package. The recipe is the counterpart of the Debian package of the same name (ci_deb.sh).
import os

from conan import ConanFile
from conan.tools.files import copy


class GucefCMakeDev( ConanFile ):
    name = "gucef-cmake-dev"
    description = "GUCEF build files: CMake modules, ProjectGenerator templates and common headers"
    url = "https://github.com/DinandVanvelzen/GUCEF"
    package_type = "build-scripts"
    topics = ( "gucef", "cmake" )

    def _repo_root( self ):
        # projects/CI/conan/gucef-cmake-dev/conanfile.py
        return os.path.normpath( os.path.join( self.recipe_folder, "..", "..", "..", ".." ) )

    def export_sources( self ):
        root = self._repo_root()
        cmake_dir = os.path.join( "projects", "CMake" )
        for file_name in os.listdir( os.path.join( root, cmake_dir ) ):
            if file_name.endswith( ".cmake" ):
                copy( self, file_name, os.path.join( root, cmake_dir ), os.path.join( self.export_sources_folder, cmake_dir ) )
        for directory in ( "Utils", "Templates", "ProjectGenTemplates", "Packages" ):
            copy( self, "*", os.path.join( root, cmake_dir, directory ), os.path.join( self.export_sources_folder, cmake_dir, directory ) )
        for directory in ( os.path.join( "common", "include" ), os.path.join( "common", "test", "include" ) ):
            copy( self, "*", os.path.join( root, directory ), os.path.join( self.export_sources_folder, directory ) )

    def package( self ):
        share = os.path.join( self.package_folder, "share", "gucef" )
        copy( self, "*", self.source_folder, share )

    def package_info( self ):
        self.cpp_info.bindirs = []
        self.cpp_info.libdirs = []
        self.cpp_info.includedirs = []
        self.cpp_info.resdirs = [ os.path.join( "share", "gucef" ) ]
