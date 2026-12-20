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

#ifndef ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H
#define ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The joints and the weights that influence each vertex of a sub mesh, a fixed number of influences per vertex; an unused influence has weight 0 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageBoneAssignments
{
    public:

    CStageBoneAssignments( void );

    /** Makes room for the vertices: every influence has joint 0 and weight 0 */
    void Reset( UInt32 vertexCount, UInt32 influencesPerVertex );

    UInt32 GetVertexCount( void ) const;

    UInt32 GetInfluencesPerVertex( void ) const;

    /** False for a vertex or an influence that is not there */
    bool SetInfluence( UInt32 vertex, UInt32 influence, UInt16 joint, Float32 weight );

    /** 0 for a vertex or an influence that is not there */
    UInt16 GetJoint( UInt32 vertex, UInt32 influence ) const;

    Float32 GetWeight( UInt32 vertex, UInt32 influence ) const;

    /** Whether the vertices are the ones that every sub mesh with this mark has: they are the same vertices, not copies */
    void SetSharedVertices( bool shared );

    bool HasSharedVertices( void ) const;

    /** The joints and the weights as arrays of vertexCount * influencesPerVertex values, the influences of a vertex together */
    const GUCEF::vector< UInt16 >& GetJoints( void ) const;
    const GUCEF::vector< Float32 >& GetWeights( void ) const;

    bool operator==( const CStageBoneAssignments& other ) const;
    bool operator!=( const CStageBoneAssignments& other ) const;

    private:

    UInt32 m_vertexCount;
    UInt32 m_influencesPerVertex;
    bool m_sharedVertices;
    GUCEF::vector< UInt16 > m_joints;
    GUCEF::vector< Float32 > m_weights;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H ? */
