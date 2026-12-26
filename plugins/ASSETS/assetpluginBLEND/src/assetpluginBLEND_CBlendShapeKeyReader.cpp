/*
 *  assetpluginBLEND: The shape keys of a mesh as morph targets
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
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#include "assetpluginBLEND_CBlendFile.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginBLEND_CBlendShapeKeyReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

/** Key.type: the keys are relative to a reference key */
static const Int64 KeyTypeRelative = 1;

/** KeyBlock.flag: the key is muted */
static const Int64 KeyBlockMute = 1 << 0;

/** The position of a vertex of a key block; false when the block does not hold the vertex */
bool
ReadPosition( const CBlendStructView& block, UInt32 vertex, Float32 position[ 3 ] )
{
    UInt64 offset = 0, bytes = 0;
    if ( !block.GetData( "data", offset, bytes ) || ( (UInt64) vertex + 1 ) * 12 > bytes )
        return false;
    const CBlendFile* file = block.GetFile();
    for ( UInt32 c=0; c<3; ++c )
        position[ c ] = file->ReadFloat32( offset + (UInt64) vertex * 12 + c * 4 );
    return true;
}

}

/*-------------------------------------------------------------------------*/

CBlendShapeKeyReader::CBlendShapeKeyReader( ASSETCONVERTER::CConversionReport& report )
    : m_report( report )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBlendShapeKeyReader::GetKeyBlocks( const CBlendStructView& mesh, CBlendStructView::TViewVector& blocks )
{GUCEF_TRACE;

    blocks.clear();
    const CBlendStructView key = mesh.Deref( "key" );
    if ( key.IsValid() )
        key.GetList( "block", blocks );
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendShapeKeyReader::Read( const CBlendStructView& mesh, const CBlendVertexGroups& groups, const GUCEF::vector< GUCEF::vector< UInt32 > >& sourceVertices, ASSETCONVERTER::CAssetMesh& out )
{GUCEF_TRACE;

    CBlendStructView::TViewVector blocks;
    GetKeyBlocks( mesh, blocks );
    if ( blocks.size() < 2 )
        return 0;
    const CORE::CString meshName = mesh.GetIdName();
    if ( KeyTypeRelative != mesh.Deref( "key" ).GetInt( "type", KeyTypeRelative ) )
    {
        m_report.AddSkipped( SourceName, meshName, "the shape keys are absolute (a sequence of shapes in time): they are not read" );
        return 0;
    }
    const Int64 vertexCount = mesh.GetInt( "totvert" );

    UInt32 added = 0;
    for ( size_t k=1; k<blocks.size(); ++k )
    {
        const CBlendStructView& block = blocks[ k ];
        const Int64 relative = block.GetInt( "relative" );
        const CBlendStructView& reference = blocks[ relative >= 0 && (size_t) relative < blocks.size() ? (size_t) relative : 0 ];
        const CORE::CString name = block.GetString( "name" );
        if ( block.GetInt( "totelem" ) != vertexCount || reference.GetInt( "totelem" ) != vertexCount )
        {
            m_report.AddWarning( SourceName, meshName, "the shape key " + name + " has " + CORE::Int64ToString( block.GetInt( "totelem" ) ) + " vertices and the mesh " + CORE::Int64ToString( vertexCount ) + ": the key is left out" );
            continue;
        }
        const CORE::CString vertexGroup = block.GetString( "vgroup" );
        const Int32 group = vertexGroup.IsNULLOrEmpty() ? -1 : groups.FindGroup( vertexGroup );
        if ( !vertexGroup.IsNULLOrEmpty() && group < 0 )
            m_report.AddApproximation( SourceName, meshName, "the vertex group " + vertexGroup + " of the shape key " + name + " does not exist: the key is not limited to it" );

        for ( size_t s=0; s<out.subMeshes.size() && s<sourceVertices.size(); ++s )
        {
            ASSETCONVERTER::CAssetMorphTarget target;
            target.name = name;
            target.defaultWeight = 0 != ( block.GetInt( "flag" ) & KeyBlockMute ) ? 0.0f : (Float32) block.GetFloat( "curval" );
            const UInt32 count = out.subMeshes[ s ].GetVertexCount();
            target.positionDeltas.assign( (size_t) count * 3, 0.0f );
            for ( UInt32 v=0; v<count && v<sourceVertices[ s ].size(); ++v )
            {
                const UInt32 source = sourceVertices[ s ][ v ];
                Float32 shape[ 3 ], base[ 3 ];
                if ( !ReadPosition( block, source, shape ) || !ReadPosition( reference, source, base ) )
                    continue;
                const Float32 scale = group >= 0 ? groups.GetWeight( source, (UInt32) group ) : 1.0f;
                for ( UInt32 c=0; c<3; ++c )
                    target.positionDeltas[ (size_t) v * 3 + c ] = ( shape[ c ] - base[ c ] ) * scale;
            }
            out.subMeshes[ s ].m_morphTargets.push_back( target );
        }
        ++added;
    }
    return added;
}

/*-------------------------------------------------------------------------*/

void
CBlendShapeKeyReader::WriteExtras( const CBlendStructView& mesh, CORE::CDataNode& extras )
{GUCEF_TRACE;

    CBlendStructView::TViewVector blocks;
    GetKeyBlocks( mesh, blocks );
    if ( blocks.size() < 2 )
        return;
    CORE::CDataNode* list = extras.AddChild( "shapeKeys", GUCEF_DATATYPE_ARRAY );
    for ( size_t k=1; k<blocks.size(); ++k )
    {
        CORE::CDataNode* item = list->AddChild( "shapeKey", GUCEF_DATATYPE_OBJECT );
        item->SetAttribute( "name", blocks[ k ].GetString( "name" ) );
        item->SetAttribute( "value", (Float32) blocks[ k ].GetFloat( "curval" ) );
        item->SetAttribute( "min", (Float32) blocks[ k ].GetFloat( "slidermin" ) );
        item->SetAttribute( "max", (Float32) blocks[ k ].GetFloat( "slidermax" ) );
        const Int64 relative = blocks[ k ].GetInt( "relative" );
        item->SetAttribute( "relativeTo", relative >= 0 && (size_t) relative < blocks.size() ? blocks[ (size_t) relative ].GetString( "name" ) : CORE::CString::Empty );
        item->SetAttribute( "vertexGroup", blocks[ k ].GetString( "vgroup" ) );
        item->SetAttribute( "muted", 0 != ( blocks[ k ].GetInt( "flag" ) & KeyBlockMute ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
