/*
 *  assetpluginBLEND: The vertex groups of a mesh and the weights of its vertices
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATA_H
#include "assetpluginBLEND_CBlendCustomData.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATA_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATALAYER_H
#include "assetpluginBLEND_CBlendCustomDataLayer.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATALAYER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATALAYER_H ? */

#include "assetpluginBLEND_CBlendVertexGroups.h"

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

/** The most influences of one vertex that are taken from a file (a count that is higher belongs to a damaged file) */
static const Int64 MaxInfluencesPerVertex = 1024;

}

/*-------------------------------------------------------------------------*/

CBlendVertexGroups::CBlendVertexGroups( void )
    : m_names()
    , m_offsets()
    , m_groups()
    , m_weights()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32 CBlendVertexGroups::GetGroupCount( void ) const { return (UInt32) m_names.size(); }
const CORE::CString& CBlendVertexGroups::GetGroupName( UInt32 group ) const { return group < m_names.size() ? m_names[ group ] : CORE::CString::Empty; }
UInt32 CBlendVertexGroups::GetVertexCount( void ) const { return m_offsets.empty() ? 0 : (UInt32) m_offsets.size() - 1; }

/*-------------------------------------------------------------------------*/

Int32
CBlendVertexGroups::FindGroup( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t g=0; g<m_names.size(); ++g )
        if ( m_names[ g ] == name )
            return (Int32) g;
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendVertexGroups::GetInfluenceCount( UInt32 vertex ) const
{GUCEF_TRACE;

    return vertex + 1 < m_offsets.size() ? m_offsets[ vertex + 1 ] - m_offsets[ vertex ] : 0;
}

UInt32
CBlendVertexGroups::GetGroupOf( UInt32 vertex, UInt32 influence ) const
{GUCEF_TRACE;

    return influence < GetInfluenceCount( vertex ) ? m_groups[ m_offsets[ vertex ] + influence ] : 0;
}

Float32
CBlendVertexGroups::GetWeightOf( UInt32 vertex, UInt32 influence ) const
{GUCEF_TRACE;

    return influence < GetInfluenceCount( vertex ) ? m_weights[ m_offsets[ vertex ] + influence ] : 0.0f;
}

Float32
CBlendVertexGroups::GetWeight( UInt32 vertex, UInt32 group ) const
{GUCEF_TRACE;

    Float32 weight = 0.0f;
    const UInt32 count = GetInfluenceCount( vertex );
    for ( UInt32 i=0; i<count; ++i )
        if ( m_groups[ m_offsets[ vertex ] + i ] == group )
            weight += m_weights[ m_offsets[ vertex ] + i ];
    return weight;
}

/*-------------------------------------------------------------------------*/

void
CBlendVertexGroups::ReadNames( const CBlendStructView& mesh, const CBlendStructView& object )
{GUCEF_TRACE;

    m_names.clear();
    CBlendStructView::TViewVector groups;
    if ( !mesh.GetList( "vertex_group_names", groups ) || groups.empty() )
        if ( object.IsValid() )
            object.GetList( "defbase", groups );
    for ( size_t g=0; g<groups.size(); ++g )
        m_names.push_back( groups[ g ].GetString( "name" ) );
}

/*-------------------------------------------------------------------------*/

bool
CBlendVertexGroups::ReadWeights( const CBlendStructView& mesh, UInt32 vertexCount )
{GUCEF_TRACE;

    const CBlendFile* file = mesh.GetFile();
    const Int32 structIndex = file->GetSdna().FindStruct( "MDeformVert" );
    if ( structIndex < 0 )
        return false;

    // the layer of the vertices in the attribute layouts, the pointer of the mesh in the older ones
    CBlendStructView first;
    CBlendCustomData vdata;
    if ( vdata.Read( mesh.Embedded( "vdata" ) ) )
    {
        const CBlendCustomDataLayer* layer = vdata.FindLayer( CBlendCustomData::TYPE_MDEFORMVERT );
        if ( GUCEF_NULL != layer && layer->HasData() )
            first = CBlendStructView( file, layer->GetDataOffset(), structIndex );
    }
    if ( !first.IsValid() )
        first = mesh.Deref( "dvert" );
    if ( !first.IsValid() )
        return false;

    m_offsets.assign( 1, 0 );
    m_groups.clear();
    m_weights.clear();
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        const CBlendStructView vertex = first.Element( v );
        Int64 count = vertex.IsValid() ? vertex.GetInt( "totweight" ) : 0;
        const CBlendStructView weights = count > 0 ? vertex.Deref( "dw" ) : CBlendStructView();
        if ( !weights.IsValid() || count > MaxInfluencesPerVertex )
            count = 0;
        for ( Int64 i=0; i<count; ++i )
        {
            const CBlendStructView weight = weights.Element( (UInt32) i );
            if ( !weight.IsValid() )
                break;
            const Int64 group = weight.GetInt( "def_nr" );
            if ( group < 0 )
                continue;
            m_groups.push_back( (UInt32) group );
            m_weights.push_back( (Float32) weight.GetFloat( "weight" ) );
        }
        m_offsets.push_back( (UInt32) m_groups.size() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendVertexGroups::Read( const CBlendStructView& mesh, const CBlendStructView& object )
{GUCEF_TRACE;

    m_names.clear();
    m_offsets.clear();
    m_groups.clear();
    m_weights.clear();
    if ( !mesh.IsValid() )
        return false;
    const Int64 vertexCount = mesh.GetInt( "totvert" );
    if ( vertexCount <= 0 || vertexCount > 0x7FFFFFFF )
        return false;
    ReadNames( mesh, object );
    return ReadWeights( mesh, (UInt32) vertexCount );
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
