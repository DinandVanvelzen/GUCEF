/*
 *  AssetWorkbenchLib: the document that tells what a capture run wrote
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

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H
#include "AssetWorkbenchLib_CPhotoboothFiles.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H ? */

#include "AssetWorkbenchLib_CCaptureResultDocument.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const CORE::CString CCaptureResultDocument::FormatName = "gucef.capture-result";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
AddTextList( CORE::CDataNode& parent, const CORE::CString& name, const char* const* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CString::StringVector list;
    for ( UInt32 i=0; i<count; ++i )
        list.push_back( values[ i ] );
    parent.SetValuesOfChildByName( name, list );
}

void
AddVector( CORE::CDataNode& parent, const CORE::CString& name, const Float32* values )
{GUCEF_TRACE;

    CORE::CDataNode* node = parent.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; GUCEF_NULL != node && i<3; ++i )
    {
        CORE::CDataNode* item = node->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 );
        if ( GUCEF_NULL != item )
            item->SetValue( CORE::CVariant( values[ i ] ) );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCaptureResultDocument::CCaptureResultDocument( void )
    : m_tree()
{GUCEF_TRACE;

    Start( CORE::CString::Empty, 0 );
}

/*-------------------------------------------------------------------------*/

CCaptureResultDocument::~CCaptureResultDocument()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CCaptureResultDocument::Start( const CORE::CString& stage, UInt32 tileSize )
{GUCEF_TRACE;

    m_tree.Clear();
    m_tree.SetName( "captureResult" );
    m_tree.SetNodeType( GUCEF_DATATYPE_OBJECT );
    m_tree.SetAttribute( "format", FormatName );
    m_tree.SetAttribute( "version", (UInt32) FormatVersion );
    m_tree.SetAttribute( "stage", stage );
    m_tree.SetAttribute( "tile", tileSize );
    m_tree.SetAttribute( "sheetSize", CAssetCapture::GetSheetSize( tileSize ) );
    m_tree.SetAttribute( "complete", false );
    m_tree.AddChild( "entries", GUCEF_DATATYPE_ARRAY );
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
CCaptureResultDocument::AddEntry( const CORE::CString& vfsPath, bool ok )
{GUCEF_TRACE;

    CORE::CDataNode* entries = m_tree.FindChild( "entries" );
    CORE::CDataNode* entry = GUCEF_NULL != entries ? entries->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) : GUCEF_NULL;
    if ( GUCEF_NULL != entry )
    {
        entry->SetAttribute( "path", vfsPath );
        entry->SetAttribute( "ok", ok );
    }
    return entry;
}

/*-------------------------------------------------------------------------*/

void
CCaptureResultDocument::AddSheet( const CORE::CString& vfsPath, const CORE::CString& fileName, const CAssetCapture::SSheetInfo& info, bool fourViewLayout )
{GUCEF_TRACE;

    CORE::CDataNode* entry = AddEntry( vfsPath, true );
    if ( GUCEF_NULL == entry )
        return;
    entry->SetAttribute( "file", fileName );
    entry->SetAttribute( "kind", CAssetTypeResolver::GetKindName( info.kind ) );

    static const char* const sheetViews[] = { "front", "side", "top", "threeQuarter" };
    static const char* const layoutViews[] = { "perspective", "front", "side", "top" };
    static const char* const pictureViews[] = { "picture" };
    if ( ASSETKIND_TEXTURE == info.kind || ASSETKIND_IMAGE == info.kind )
        AddTextList( *entry, "views", pictureViews, 1 );
    else
        AddTextList( *entry, "views", fourViewLayout ? layoutViews : sheetViews, 4 );

    if ( info.hasBounds )
    {
        CORE::CDataNode* bounds = entry->AddChild( "bounds", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL != bounds )
        {
            AddVector( *bounds, "min", info.boundsMin );
            AddVector( *bounds, "max", info.boundsMax );
        }
    }
    if ( 0 == info.meshCount && 0 == info.pictureWidth )
        return;
    CORE::CDataNode* statistics = entry->AddChild( "statistics", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == statistics )
        return;
    if ( 0 != info.pictureWidth )
    {
        statistics->SetAttribute( "width", info.pictureWidth );
        statistics->SetAttribute( "height", info.pictureHeight );
        return;
    }
    statistics->SetAttribute( "meshes", info.meshCount );
    statistics->SetAttribute( "subMeshes", info.statistics.subMeshCount );
    statistics->SetAttribute( "vertices", info.statistics.vertexCount );
    statistics->SetAttribute( "triangles", info.statistics.triangleCount );
    statistics->SetAttribute( "bones", info.statistics.boneCount );
    statistics->SetAttribute( "animations", info.statistics.animationCount );
    statistics->SetAttribute( "lodLevels", info.statistics.lodLevelCount );
    statistics->SetAttribute( "materials", info.statistics.materialCount );
    statistics->SetAttribute( "textures", info.statistics.textureCount );
    statistics->SetAttribute( "uvSets", info.statistics.uvSetCount );
    statistics->SetAttribute( "textureMemoryBytes", info.statistics.textureMemory );
    statistics->SetAttribute( "hasNormals", info.statistics.hasNormals );
    statistics->SetAttribute( "hasTangents", info.statistics.hasTangents );
    statistics->SetAttribute( "hasVertexColours", info.statistics.hasVertexColours );
    statistics->SetAttribute( "hasSkeleton", info.statistics.hasSkeleton );
}

/*-------------------------------------------------------------------------*/

void
CCaptureResultDocument::AddFailure( const CORE::CString& vfsPath, const CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CDataNode* entry = AddEntry( vfsPath, false );
    if ( GUCEF_NULL != entry )
        entry->SetAttribute( "reason", reason );
}

/*-------------------------------------------------------------------------*/

void
CCaptureResultDocument::SetComplete( void )
{GUCEF_TRACE;

    m_tree.SetAttribute( "complete", true );
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CCaptureResultDocument::GetTree( void ) const
{GUCEF_TRACE;

    return m_tree;
}

/*-------------------------------------------------------------------------*/

bool
CCaptureResultDocument::Save( const CORE::CString& path, CORE::CString& problem ) const
{GUCEF_TRACE;

    return CPhotoboothFiles::SaveJson( path, m_tree, problem );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
