/*
 *  assetpluginASSIMP: CAssimpVfsIOSystem
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPVFSIOSYSTEM_H
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPVFSIOSYSTEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef CreateDirectory
#undef CreateDirectory
#endif

#include <assimp/IOSystem.hpp>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H
#include "assetpluginASSIMP_macros.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The file system of assimp over the VFS: the paths assimp asks for are VFS paths. A path that has no file as written is
 *  looked for in its folder without regard to the case of the name, since the names inside model files are those of the
 *  computer of their artist (3DS, X and LightWave files name their neighbours in any case). The files that were opened are
 *  recorded: they are the dependencies of the import besides the model itself. Read only.
 */
class GUCEF_ASSETPLUGIN_ASSIMP_EXPORT_CPP CAssimpVfsIOSystem : public Assimp::IOSystem
{
    public:

    CAssimpVfsIOSystem( void );

    virtual ~CAssimpVfsIOSystem();

    virtual bool Exists( const char* file ) const GUCEF_VIRTUAL_OVERRIDE;

    /** '/' */
    virtual char getOsSeparator( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Opens the file for reading; a mode that writes gives a NULL pointer, as does a file the VFS does not have */
    virtual Assimp::IOStream* Open( const char* file, const char* mode = "rb" ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Close( Assimp::IOStream* stream ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the paths are the same file: equal when the case is ignored, after the separators and the '.' and '..' parts are resolved */
    virtual bool ComparePaths( const char* one, const char* second ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The VFS paths of the files that were opened, in the order of the first opening */
    const CORE::CString::StringVector& GetOpenedFiles( void ) const;

    /** The VFS path of the file as the VFS has it, empty when it has no such file */
    static CORE::CString ResolveFile( const char* file );

    /** The path with '/' as separator and the '.' and '..' parts resolved; no separator at the start or the end */
    static CORE::CString Collapse( const CORE::CString& path );

    private:

    CAssimpVfsIOSystem( const CAssimpVfsIOSystem& src );            /**< not implemented */
    CAssimpVfsIOSystem& operator=( const CAssimpVfsIOSystem& src ); /**< not implemented */

    CORE::CString::StringVector m_openedFiles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPVFSIOSYSTEM_H ? */
