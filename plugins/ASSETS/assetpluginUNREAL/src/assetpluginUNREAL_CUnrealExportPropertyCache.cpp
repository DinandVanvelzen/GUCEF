/*
 *  assetpluginUNREAL: The tagged properties of the exports of packages, read once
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealExportPropertyCache::CUnrealExportPropertyCache( void )
    : m_nodes()
    , m_readCount( 0 )
    , m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealExportPropertyCache::~CUnrealExportPropertyCache()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealExportPropertyCache::MakeKey( const CUnrealPackage& package, Int32 exportIndex )
{GUCEF_TRACE;

    return CORE::PointerToString( &package ) + "#" + CORE::Int32ToString( exportIndex );
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnrealExportPropertyCache::Get( CUnrealPackage& package, Int32 exportIndex )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( exportIndex < 0 || (size_t) exportIndex >= exports.size() )
    {
        m_error = "The index " + CORE::Int32ToString( exportIndex ) + " is not an export of the package, which has " + CORE::UInt64ToString( exports.size() ) + " exports";
        return GUCEF_NULL;
    }

    const CORE::CString key = MakeKey( package, exportIndex );
    TNodeMap::const_iterator known = m_nodes.find( key );
    if ( known != m_nodes.end() )
    {
        if ( GUCEF_NULL == known->second )
            m_error = "The properties of the export " + CORE::Int32ToString( exportIndex ) + " could not be read";
        return known->second;
    }

    ++m_readCount;
    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( (UInt32) exportIndex, reader ) )
    {
        m_error = "The data of the export " + CORE::Int32ToString( exportIndex ) + " cannot be opened";
        m_nodes[ key ] = GUCEF_NULL;
        return GUCEF_NULL;
    }
    CORE::CDataNode* root = new CORE::CDataNode( "root" );
    CUnrealPropertyReader properties( package );
    if ( !properties.ReadExport( reader, *root, package.GetClassName( exports[ (size_t) exportIndex ] ) ) )
    {
        m_error = "The properties of the export " + CORE::Int32ToString( exportIndex ) + " cannot be read: " + reader.GetError();
        delete root;
        m_nodes[ key ] = GUCEF_NULL;
        return GUCEF_NULL;
    }
    m_nodes[ key ] = root;
    return root;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealExportPropertyCache::GetReadCount( void ) const
{GUCEF_TRACE;

    return m_readCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealExportPropertyCache::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

void
CUnrealExportPropertyCache::Clear( void )
{GUCEF_TRACE;

    for ( TNodeMap::iterator i=m_nodes.begin(); i!=m_nodes.end(); ++i )
        delete i->second;
    m_nodes.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
