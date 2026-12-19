/*
 *  assetpluginBLEND: The state that the evaluators of the modifiers of one object share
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

#include "assetpluginBLEND_CBlendModifierContext.h"

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSIDENAME_H
#include "assetpluginBLEND_CBlendSideName.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSIDENAME_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSIDENAME_H ? */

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

CBlendModifierContext::CBlendModifierContext( const CBlendStructView& object, const CORE::CString& name, const ASSETCONVERTER::CAssetMesh& mesh, CBlendMeshEditor::TFaceMaps& faces,
                                              ASSETCONVERTER::CConversionReport& report, CBlendModifierEnvironment* environment )
    : m_object( object )
    , m_name( name )
    , m_faces( faces )
    , m_report( report )
    , m_environment( environment )
    , m_origins()
    , m_hasOrigins( true )
{GUCEF_TRACE;

    m_origins.resize( mesh.subMeshes.size() );
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const UInt32 count = mesh.subMeshes[ s ].GetVertexCount();
        m_origins[ s ].resize( count );
        for ( UInt32 v=0; v<count; ++v )
            m_origins[ s ][ v ] = v;
    }
}

/*-------------------------------------------------------------------------*/

const CBlendStructView&
CBlendModifierContext::GetObject( void ) const
{GUCEF_TRACE;

    return m_object;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBlendModifierContext::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CConversionReport&
CBlendModifierContext::GetReport( void ) const
{GUCEF_TRACE;

    return m_report;
}

/*-------------------------------------------------------------------------*/

CBlendMeshEditor::TFaceMaps&
CBlendModifierContext::GetFaces( void )
{GUCEF_TRACE;

    return m_faces;
}

/*-------------------------------------------------------------------------*/

CBlendModifierEnvironment*
CBlendModifierContext::GetEnvironment( void ) const
{GUCEF_TRACE;

    return m_environment;
}

/*-------------------------------------------------------------------------*/

bool
CBlendModifierContext::HasOrigins( void ) const
{GUCEF_TRACE;

    return m_hasOrigins;
}

/*-------------------------------------------------------------------------*/

void
CBlendModifierContext::DropOrigins( void )
{GUCEF_TRACE;

    m_hasOrigins = false;
    m_origins.clear();
}

/*-------------------------------------------------------------------------*/

CBlendModifierContext::TUInt32Vector&
CBlendModifierContext::GetOrigins( UInt32 subMesh )
{GUCEF_TRACE;

    if ( subMesh >= m_origins.size() )
        m_origins.resize( (size_t) subMesh + 1 );
    return m_origins[ subMesh ];
}

/*-------------------------------------------------------------------------*/

bool
CBlendModifierContext::GetGroupWeight( UInt32 subMesh, UInt32 vertex, const CORE::CString& group, Float32& weight ) const
{GUCEF_TRACE;

    if ( !m_hasOrigins || GUCEF_NULL == m_environment || subMesh >= m_origins.size() || vertex >= m_origins[ subMesh ].size() )
        return false;
    const UInt32 origin = m_origins[ subMesh ][ vertex ];
    const CORE::CString name = 0 != ( origin & OriginMirrored ) ? CBlendSideName::Flipped( group ) : group;
    return m_environment->GetVertexGroupWeight( m_object, name, subMesh, origin & ~OriginMirrored, weight );
}

/*-------------------------------------------------------------------------*/

bool
CBlendModifierContext::GetObjectMatrix( MATH::TFloat32Matrix4D& matrix ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_environment && m_environment->GetObjectMatrix( m_object, matrix );
}

/*-------------------------------------------------------------------------*/

bool
CBlendModifierContext::GetPointedMatrix( const CBlendStructView& pointer, MATH::TFloat32Matrix4D& matrix ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_environment )
        return false;
    const CBlendStructView object = m_environment->ResolveObject( pointer );
    return object.IsValid() && m_environment->GetObjectMatrix( object, matrix );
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
