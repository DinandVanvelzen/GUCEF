/*
 *  AssetWorkbenchLib: the joints and weights that influence each vertex of a sub mesh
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

#include "AssetWorkbenchLib_CStageBoneAssignments.h"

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

CStageBoneAssignments::CStageBoneAssignments( void )
    : m_vertexCount( 0 )
    , m_influencesPerVertex( 0 )
    , m_sharedVertices( false )
    , m_joints()
    , m_weights()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStageBoneAssignments::Reset( UInt32 vertexCount, UInt32 influencesPerVertex )
{GUCEF_TRACE;

    m_vertexCount = vertexCount;
    m_influencesPerVertex = influencesPerVertex;
    m_sharedVertices = false;
    const size_t total = (size_t) vertexCount * (size_t) influencesPerVertex;
    m_joints.assign( total, 0 );
    m_weights.assign( total, 0.0f );
}

/*-------------------------------------------------------------------------*/

UInt32
CStageBoneAssignments::GetVertexCount( void ) const
{GUCEF_TRACE;

    return m_vertexCount;
}

/*-------------------------------------------------------------------------*/

void
CStageBoneAssignments::SetSharedVertices( bool shared )
{GUCEF_TRACE;

    m_sharedVertices = shared;
}

/*-------------------------------------------------------------------------*/

bool
CStageBoneAssignments::HasSharedVertices( void ) const
{GUCEF_TRACE;

    return m_sharedVertices;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageBoneAssignments::GetInfluencesPerVertex( void ) const
{GUCEF_TRACE;

    return m_influencesPerVertex;
}

/*-------------------------------------------------------------------------*/

bool
CStageBoneAssignments::SetInfluence( UInt32 vertex, UInt32 influence, UInt16 joint, Float32 weight )
{GUCEF_TRACE;

    if ( vertex >= m_vertexCount || influence >= m_influencesPerVertex )
        return false;
    const size_t at = (size_t) vertex * (size_t) m_influencesPerVertex + (size_t) influence;
    m_joints[ at ] = joint;
    m_weights[ at ] = weight;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt16
CStageBoneAssignments::GetJoint( UInt32 vertex, UInt32 influence ) const
{GUCEF_TRACE;

    if ( vertex >= m_vertexCount || influence >= m_influencesPerVertex )
        return 0;
    return m_joints[ (size_t) vertex * (size_t) m_influencesPerVertex + (size_t) influence ];
}

/*-------------------------------------------------------------------------*/

Float32
CStageBoneAssignments::GetWeight( UInt32 vertex, UInt32 influence ) const
{GUCEF_TRACE;

    if ( vertex >= m_vertexCount || influence >= m_influencesPerVertex )
        return 0.0f;
    return m_weights[ (size_t) vertex * (size_t) m_influencesPerVertex + (size_t) influence ];
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< UInt16 >&
CStageBoneAssignments::GetJoints( void ) const
{GUCEF_TRACE;

    return m_joints;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< Float32 >&
CStageBoneAssignments::GetWeights( void ) const
{GUCEF_TRACE;

    return m_weights;
}

/*-------------------------------------------------------------------------*/

bool
CStageBoneAssignments::operator==( const CStageBoneAssignments& other ) const
{GUCEF_TRACE;

    return m_vertexCount == other.m_vertexCount && m_influencesPerVertex == other.m_influencesPerVertex &&
           m_joints == other.m_joints && m_weights == other.m_weights;
}

/*-------------------------------------------------------------------------*/

bool
CStageBoneAssignments::operator!=( const CStageBoneAssignments& other ) const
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
