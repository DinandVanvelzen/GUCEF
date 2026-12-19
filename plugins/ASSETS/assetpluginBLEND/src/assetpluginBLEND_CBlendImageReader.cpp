/*
 *  assetpluginBLEND: The images of a Blender file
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

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#include "AssetConverterLib_CAssetPackManifest.h"
#define ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#endif /* ASSETCONVERTERLIB_CASSETPACKMANIFEST_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#include "assetpluginBLEND_CBlendImageReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

/** The extension that the first bytes of an image file say it has; empty for a format without a signature */
CORE::CString
ExtensionOfContent( const UInt8* bytes, UInt32 size )
{
    if ( size >= 4 && 0x89 == bytes[ 0 ] && 'P' == bytes[ 1 ] && 'N' == bytes[ 2 ] && 'G' == bytes[ 3 ] )
        return "png";
    if ( size >= 3 && 0xFF == bytes[ 0 ] && 0xD8 == bytes[ 1 ] && 0xFF == bytes[ 2 ] )
        return "jpg";
    if ( size >= 2 && 'B' == bytes[ 0 ] && 'M' == bytes[ 1 ] )
        return "bmp";
    if ( size >= 4 && 'G' == bytes[ 0 ] && 'I' == bytes[ 1 ] && 'F' == bytes[ 2 ] && '8' == bytes[ 3 ] )
        return "gif";
    if ( size >= 12 && 'R' == bytes[ 0 ] && 'I' == bytes[ 1 ] && 'F' == bytes[ 2 ] && 'F' == bytes[ 3 ] && 'W' == bytes[ 8 ] && 'E' == bytes[ 9 ] && 'B' == bytes[ 10 ] && 'P' == bytes[ 11 ] )
        return "webp";
    if ( size >= 4 && 'D' == bytes[ 0 ] && 'D' == bytes[ 1 ] && 'S' == bytes[ 2 ] && ' ' == bytes[ 3 ] )
        return "dds";
    if ( size >= 4 && 0x76 == bytes[ 0 ] && 0x2F == bytes[ 1 ] && 0x31 == bytes[ 2 ] && 0x01 == bytes[ 3 ] )
        return "exr";
    if ( size >= 4 && ( ( 'I' == bytes[ 0 ] && 'I' == bytes[ 1 ] && 42 == bytes[ 2 ] && 0 == bytes[ 3 ] ) || ( 'M' == bytes[ 0 ] && 'M' == bytes[ 1 ] && 0 == bytes[ 2 ] && 42 == bytes[ 3 ] ) ) )
        return "tif";
    if ( size >= 2 && '#' == bytes[ 0 ] && '?' == bytes[ 1 ] )
        return "hdr";
    return CORE::CString::Empty;
}

}

/*-------------------------------------------------------------------------*/

CBlendImageReader::CBlendImageReader( CBlendPathResolver& resolver, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_resolver( resolver )
    , m_context( context )
    , m_scene( scene )
    , m_report( report )
    , m_resolved()
    , m_embedded()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBlendImageReader::IsEmbedded( const CORE::CString& path ) const
{GUCEF_TRACE;

    return m_embedded.find( path ) != m_embedded.end();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendImageReader::ExtractPacked( const CBlendStructView& image, const CBlendStructView& packed, const CORE::CString& filePath )
{GUCEF_TRACE;

    const CORE::CString imageName = image.GetIdName();
    const Int64 size = packed.GetInt( "size" );
    UInt64 dataOffset = 0, available = 0;
    if ( size <= 0 || !packed.GetData( "data", dataOffset, available ) || (UInt64) size > available )
    {
        m_report.AddWarning( SourceName, imageName, "the packed image has no usable content" );
        return CORE::CString::Empty;
    }
    const CORE::CString intermediate = m_context.GetManifest().GetIntermediatePath();
    if ( intermediate.IsNULLOrEmpty() )
    {
        m_report.AddWarning( SourceName, imageName, "the image is packed in the file and the manifest has no intermediate folder to extract it to" );
        return CORE::CString::Empty;
    }

    const UInt8* bytes = image.GetFile()->GetBytes( dataOffset, (UInt64) size );
    CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( filePath.ReplaceChar( '\\', '/' ) );
    if ( name.IsNULLOrEmpty() )
        name = imageName;
    if ( ASSETCONVERTER::CVfsPaths::ExtensionOf( name ).IsNULLOrEmpty() )
    {
        const CORE::CString extension = ExtensionOfContent( bytes, (UInt32) size );
        name += extension.IsNULLOrEmpty() ? CORE::CString( ".bin" ) : "." + extension;
    }

    CORE::CString assetPath;
    if ( !m_context.ToAssetPath( m_resolver.GetBlendPath(), assetPath ) )
        assetPath = ASSETCONVERTER::CVfsPaths::NameOf( m_resolver.GetBlendPath() );
    CORE::CString path = ASSETCONVERTER::CVfsPaths::Join( intermediate, "embedded/" + ASSETCONVERTER::CVfsPaths::WithoutExtension( assetPath ) );
    path = ASSETCONVERTER::CVfsPaths::Join( path, name );

    CORE::CDynamicBuffer content( reinterpret_cast< const char* >( bytes ), (UInt32) size, false );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    if ( !vfs.StoreAsFile( path, content, 0, true ) )
    {
        m_report.AddWarning( SourceName, imageName, "the packed image " + name + " cannot be extracted to " + path );
        return CORE::CString::Empty;
    }
    m_report.AddOutputFile( path, CORE::CString::StringVector() );
    m_embedded.insert( path );
    return path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendImageReader::Resolve( const CBlendStructView& image )
{GUCEF_TRACE;

    if ( !image.IsValid() )
        return CORE::CString::Empty;
    const UInt64 key = ( (UInt64) reinterpret_cast< size_t >( image.GetFile() ) << 1 ) ^ image.GetOffset();
    TResolvedMap::const_iterator known = m_resolved.find( key );
    if ( known != m_resolved.end() )
        return (*known).second;

    const CORE::CString imageName = image.GetIdName();
    const CORE::CString filePath = image.Has( "filepath" ) ? image.GetString( "filepath" ) : image.GetString( "name" );
    CORE::CString result;

    // the pixels inside the file: a list of packed files (2.7x and later) or one packed file
    CBlendStructView packed = image.Deref( "packedfile" );
    if ( !packed.IsValid() )
    {
        CBlendStructView::TViewVector entries;
        if ( image.GetList( "packedfiles", entries ) && !entries.empty() )
            packed = entries.front().Deref( "packedfile" );
    }
    if ( packed.IsValid() )
        result = ExtractPacked( image, packed, filePath );
    else
    {
        const Int64 source = image.GetInt( "source", 1 );
        if ( 4 == source || 5 == source )
            m_report.AddSkipped( SourceName, imageName, "the image is generated or a viewer: it has no file" );
        else
        if ( filePath.IsNULLOrEmpty() )
            m_report.AddSkipped( SourceName, imageName, "the image has no file and no packed content" );
        else
        {
            result = m_resolver.Resolve( filePath );
            if ( result.IsNULLOrEmpty() )
            {
                m_report.AddWarning( SourceName, imageName, "the image file " + filePath + " is not in the pack: the slot stays empty" );
                m_scene.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, filePath );
            }
            else
            {
                m_scene.AddDependency( result );
                m_scene.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, result, filePath );
            }
        }
    }
    m_resolved[ key ] = result;
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
