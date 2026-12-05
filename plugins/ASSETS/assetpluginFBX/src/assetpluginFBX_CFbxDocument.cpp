/*
 *  assetpluginFBX: an FBX file, or a Wavefront OBJ file with its material libraries, read through the VFS with ufbx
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "assetpluginFBX_CFbxDocument.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace FBX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The names of the "mtllib" statements of an OBJ file: the rest of each such line */
CORE::CString::StringVector
FindMaterialLibraries( const CORE::CDynamicBuffer& file )
{GUCEF_TRACE;

    static const char keyword[] = "mtllib";
    const UInt32 keywordLength = (UInt32) sizeof( keyword ) - 1;
    CORE::CString::StringVector names;
    const char* text = static_cast< const char* >( file.GetConstBufferPtr() );
    const UInt32 size = file.GetDataSize();
    UInt32 line = 0;
    while ( line < size )
    {
        UInt32 end = line;
        while ( end < size && '\n' != text[ end ] && '\r' != text[ end ] )
            ++end;
        UInt32 first = line;
        while ( first < end && ( ' ' == text[ first ] || '\t' == text[ first ] ) )
            ++first;
        if ( end - first > keywordLength && 0 == memcmp( text + first, keyword, keywordLength ) &&
             ( ' ' == text[ first + keywordLength ] || '\t' == text[ first + keywordLength ] ) )
        {
            UInt32 from = first + keywordLength;
            while ( from < end && ( ' ' == text[ from ] || '\t' == text[ from ] ) )
                ++from;
            UInt32 to = end;
            while ( to > from && ( ' ' == text[ to - 1 ] || '\t' == text[ to - 1 ] ) )
                --to;
            if ( to > from )
                names.push_back( CORE::CString( text + from, to - from ) );
        }
        line = end + 1;
    }
    return names;
}

/** The material libraries the OBJ file names (else the one named as the file), one after another */
void
LoadMaterialLibraries( const CORE::CString& objPath, const CORE::CDynamicBuffer& file, CORE::CDynamicBuffer& libraries )
{GUCEF_TRACE;

    libraries.Clear();
    CORE::CString::StringVector names = FindMaterialLibraries( file );
    if ( names.empty() )
        names.push_back( ASSETCONVERTER::CVfsPaths::NameOf( ASSETCONVERTER::CVfsPaths::WithoutExtension( objPath ) ) + ".mtl" );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = ASSETCONVERTER::CVfsPaths::FolderOf( objPath );
    for ( size_t i=0; i<names.size(); ++i )
    {
        const CORE::CString name = names[ i ].ReplaceChar( '\\', '/' );
        CORE::CString path = ASSETCONVERTER::CVfsPaths::Join( folder, name );
        // a path of another computer: the file of that name beside the OBJ
        if ( !vfs.FileExists( path ) )
            path = ASSETCONVERTER::CVfsPaths::Join( folder, ASSETCONVERTER::CVfsPaths::NameOf( name ) );
        CORE::CDynamicBuffer library;
        if ( !vfs.FileExists( path ) || !vfs.LoadFile( library, path, "rb" ) || 0 == library.GetDataSize() )
            continue;
        libraries.Append( library.GetConstBufferPtr(), library.GetDataSize() );
        libraries.Append( "\n", 1 );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFbxDocument::CFbxDocument( void )
    : m_scene( GUCEF_NULL )
    , m_path()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFbxDocument::~CFbxDocument()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CFbxDocument::Clear( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_scene )
    {
        ufbx_free_scene( m_scene );
        m_scene = GUCEF_NULL;
    }
    m_path.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CFbxDocument::IsLoaded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_scene;
}

/*-------------------------------------------------------------------------*/

const ufbx_scene*
CFbxDocument::GetScene( void ) const
{GUCEF_TRACE;

    return m_scene;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFbxDocument::GetPath( void ) const
{GUCEF_TRACE;

    return m_path;
}

/*-------------------------------------------------------------------------*/

bool
CFbxDocument::Load( const CORE::CString& vfsPath, CORE::CString& problem )
{GUCEF_TRACE;

    Clear();
    CORE::CDynamicBuffer file;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( file, vfsPath, "rb" ) )
    {
        problem = "the file " + vfsPath + " cannot be read";
        return false;
    }
    m_path = vfsPath;

    ufbx_load_opts options;
    memset( &options, 0, sizeof( options ) );
    options.filename.data = vfsPath.C_String();
    options.filename.length = vfsPath.ByteSize() > 0 ? vfsPath.ByteSize() - 1 : 0;
    options.generate_missing_normals = true;
    options.clean_skin_weights = true;
    options.ignore_missing_external_files = true;
    options.geometry_transform_handling = UFBX_GEOMETRY_TRANSFORM_HANDLING_MODIFY_GEOMETRY;
    options.inherit_mode_handling = UFBX_INHERIT_MODE_HANDLING_COMPENSATE;
    options.pivot_handling = UFBX_PIVOT_HANDLING_ADJUST_TO_PIVOT;

    CORE::CDynamicBuffer libraries;
    if ( "obj" == ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath ) )
    {
        // an OBJ file says neither its axes nor its unit: taken as glTF has them, +Y up and metres
        options.file_format = UFBX_FILE_FORMAT_OBJ;
        options.obj_axes = ufbx_axes_right_handed_y_up;
        options.obj_unit_meters = 1.0;
        LoadMaterialLibraries( vfsPath, file, libraries );
        options.obj_mtl_data.data = libraries.GetConstBufferPtr();
        options.obj_mtl_data.size = libraries.GetDataSize();
    }

    ufbx_error error;
    memset( &error, 0, sizeof( error ) );
    m_scene = ufbx_load_memory( file.GetConstBufferPtr(), file.GetDataSize(), &options, &error );
    if ( GUCEF_NULL == m_scene )
    {
        char text[ 512 ];
        ufbx_format_error( text, sizeof( text ), &error );
        problem = vfsPath + ": " + CORE::CString( text );
        m_path.Clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace FBX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
