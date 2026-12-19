/*
 *  AssetWorkbenchLib: the colours of the vertices of the sub meshes of a model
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

#include "AssetWorkbenchLib_CStageVertexColours.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStageVertexColours::CStageVertexColours( void )
    : m_subMeshes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStageVertexColours::Clear( void )
{GUCEF_TRACE;

    m_subMeshes.clear();
}

/*-------------------------------------------------------------------------*/

void
CStageVertexColours::SetSubMeshCount( UInt32 count )
{GUCEF_TRACE;

    m_subMeshes.resize( count );
}

/*-------------------------------------------------------------------------*/

UInt32
CStageVertexColours::GetSubMeshCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_subMeshes.size();
}

/*-------------------------------------------------------------------------*/

bool
CStageVertexColours::SetColours( UInt32 subMeshIndex, const TColourVector& rgba )
{GUCEF_TRACE;

    if ( subMeshIndex >= m_subMeshes.size() || 0 != rgba.size() % 4 )
        return false;
    m_subMeshes[ subMeshIndex ] = rgba;
    return true;
}

/*-------------------------------------------------------------------------*/

const CStageVertexColours::TColourVector*
CStageVertexColours::GetColours( UInt32 subMeshIndex ) const
{GUCEF_TRACE;

    return subMeshIndex < m_subMeshes.size() ? &m_subMeshes[ subMeshIndex ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageVertexColours::GetVertexCount( UInt32 subMeshIndex ) const
{GUCEF_TRACE;

    return subMeshIndex < m_subMeshes.size() ? (UInt32) ( m_subMeshes[ subMeshIndex ].size() / 4 ) : 0;
}

/*-------------------------------------------------------------------------*/

bool
CStageVertexColours::operator==( const CStageVertexColours& other ) const
{GUCEF_TRACE;

    return m_subMeshes == other.m_subMeshes;
}

/*-------------------------------------------------------------------------*/

bool
CStageVertexColours::operator!=( const CStageVertexColours& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
