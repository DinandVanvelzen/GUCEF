/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYERFILE_H
#include "assetpluginUSD_CUsdLayerFile.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYERFILE_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYERFILE_H ? */

#include "assetpluginUSD_CUsdAssetResolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The number of bytes of the text without the terminator */
static UInt32
ByteLength( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

CUsdAssetResolver::CUsdAssetResolver( void )
    : m_layers()
    , m_layerIndex()
    , m_failed()
    , m_failedReasons()
    , m_packages()
    , m_packageSources()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdAssetResolver::~CUsdAssetResolver()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CUsdAssetResolver::Clear( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_layers.size(); ++i )
        delete m_layers[ i ];
    m_layers.clear();
    m_layerIndex.clear();
    m_failed.clear();
    m_failedReasons.clear();
    for ( size_t i=0; i<m_packages.size(); ++i )
        delete m_packages[ i ];
    m_packages.clear();
    m_packageSources.clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdAssetResolver::Collapse( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString::StringVector parts;
    const CORE::CString text = path.ReplaceChar( '\\', '/' );
    const bool absolute = !text.IsNULLOrEmpty() && '/' == text[ 0 ];
    CORE::CString current;
    const UInt32 length = ByteLength( text );
    for ( UInt32 i=0; i<=length; ++i )
    {
        if ( i == length || '/' == text.C_String()[ i ] )
        {
            if ( current == ".." )
            {
                if ( !parts.empty() && parts.back() != ".." )
                    parts.pop_back();
                else
                if ( !absolute )
                    parts.push_back( current );
            }
            else
            if ( !current.IsNULLOrEmpty() && current != "." )
                parts.push_back( current );
            current.Clear();
        }
        else
            current += CORE::CString( text.C_String() + i, 1 );
    }
    CORE::CString result = absolute ? CORE::CString( "/" ) : CORE::CString();
    for ( size_t i=0; i<parts.size(); ++i )
    {
        if ( i > 0 )
            result += "/";
        result += parts[ i ];
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdAssetResolver::FolderOf( const CORE::CString& path )
{GUCEF_TRACE;

    const char* bytes = path.C_String();
    UInt32 size = ByteLength( path );
    while ( size > 0 && '/' != bytes[ size - 1 ] && '\\' != bytes[ size - 1 ] )
        --size;
    return size > 0 ? CORE::CString( bytes, size - 1 ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CUsdAssetResolver::IsAbsolute( const CORE::CString& path )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return false;
    return '/' == path[ 0 ] || '\\' == path[ 0 ] || path.HasChar( ':' ) >= 0;
}

/*-------------------------------------------------------------------------*/

Int32
CUsdAssetResolver::FindPackageOf( const CORE::CString& identifier ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_packages.size(); ++i )
    {
        const CORE::CString prefix = m_packages[ i ]->GetMountName() + "/";
        if ( identifier.StartsWith( prefix ) )
            return (Int32) i;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CUsdAssetResolver::Exists( const CORE::CString& identifier ) const
{GUCEF_TRACE;

    if ( identifier.IsNULLOrEmpty() )
        return false;
    return VFS::CVfsGlobal::Instance()->GetVfs().FileExists( identifier ) || CORE::FileExists( identifier );
}

/*-------------------------------------------------------------------------*/

bool
CUsdAssetResolver::ReadFile( const CORE::CString& identifier, CORE::CDynamicBuffer& content ) const
{GUCEF_TRACE;

    content.Clear( true );
    return VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( content, identifier ) || content.LoadContentFromFile( identifier );
}

/*-------------------------------------------------------------------------*/

bool
CUsdAssetResolver::ResolveRoot( const CORE::CString& path, CORE::CString& identifier, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !ReadFile( path, bytes ) )
    {
        error = "The file " + path + " cannot be read";
        return false;
    }
    if ( !CUsdPackage::IsPackage( static_cast< const UInt8* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize() ) )
    {
        identifier = path;
        return true;
    }
    CUsdPackage* package = GUCEF_NEW CUsdPackage();
    if ( !package->Open( bytes, error ) )
    {
        delete package;
        return false;
    }
    m_packages.push_back( package );
    m_packageSources.push_back( path );
    identifier = package->GetMountName() + "/" + package->GetDefaultLayerPath();
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdAssetResolver::Resolve( const CORE::CString& anchorIdentifier, const CORE::CString& assetPath )
{GUCEF_TRACE;

    if ( assetPath.IsNULLOrEmpty() )
        return CORE::CString::Empty;

    if ( IsAbsolute( assetPath ) )
    {
        const CORE::CString absolute = Collapse( assetPath );
        return Exists( absolute ) ? absolute : CORE::CString::Empty;
    }

    const CORE::CString candidate = Collapse( FolderOf( anchorIdentifier ) + "/" + assetPath );
    if ( Exists( candidate ) )
        return candidate;

    // a file that a layer of a package names and the package does not hold may lie next to the package
    const Int32 package = FindPackageOf( anchorIdentifier );
    if ( package >= 0 )
    {
        const CORE::CString nextTo = Collapse( FolderOf( m_packageSources[ package ] ) + "/" + assetPath );
        if ( Exists( nextTo ) )
            return nextTo;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CUsdLayer*
CUsdAssetResolver::GetLayer( const CORE::CString& identifier, CORE::CString& error )
{GUCEF_TRACE;

    TIndexMap::const_iterator known = m_layerIndex.find( identifier );
    if ( known != m_layerIndex.end() )
        return m_layers[ (*known).second ];
    TIndexMap::const_iterator failed = m_failed.find( identifier );
    if ( failed != m_failed.end() )
    {
        error = m_failedReasons[ (*failed).second ];
        return GUCEF_NULL;
    }

    CUsdLayer* layer = GUCEF_NEW CUsdLayer();
    if ( !CUsdLayerFile::ReadFile( identifier, *layer, error ) )
    {
        delete layer;
        m_failed[ identifier ] = (UInt32) m_failedReasons.size();
        m_failedReasons.push_back( error );
        return GUCEF_NULL;
    }
    m_layerIndex[ identifier ] = (UInt32) m_layers.size();
    m_layers.push_back( layer );
    return layer;
}

/*-------------------------------------------------------------------------*/

bool
CUsdAssetResolver::IsPackageFile( const CORE::CString& identifier ) const
{GUCEF_TRACE;

    return FindPackageOf( identifier ) >= 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdAssetResolver::GetPackageCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_packages.size();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdAssetResolver::GetPackageSource( UInt32 index ) const
{GUCEF_TRACE;

    return m_packageSources[ index ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdAssetResolver::GetPackageMountName( UInt32 index ) const
{GUCEF_TRACE;

    return m_packages[ index ]->GetMountName();
}

/*-------------------------------------------------------------------------*/

void
CUsdAssetResolver::DetachPackages( GUCEF::vector< CUsdPackage* >& packages, CORE::CString::StringVector& sources )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_packages.size(); ++i )
    {
        packages.push_back( m_packages[ i ] );
        sources.push_back( m_packageSources[ i ] );
    }
    m_packages.clear();
    m_packageSources.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
