/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_CTCONSTRAINTGRAPH_H
#define GUCEF_PHYSICS_CTCONSTRAINTGRAPH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Persistent 24-colour constraint graph + serial overflow bucket (design §6.8).
 *  Within each colour 0..23, no two constraints share a dynamic body, so solving
 *  constraints within a colour is race-free and bit-identical across thread counts.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CConstraintGraph
{
    public:

    enum
    {
        MaxColors        = 24U,
        OverflowColor    = 24U,
        ColorBucketCount = 25U
    };

    CConstraintGraph( void );
    ~CConstraintGraph();

    void Clear( void );
    void ResetBuckets( UInt32 bodyCapacity );

    /**
     *  Assigns a constraint to its preferredColor (if in [0, 23] and conflict-free),
     *  otherwise the lowest conflict-free colour in [0, 23], or OverflowColor (24).
     *  Returns the assigned colour index.
     */
    UInt8 AssignConstraint( UInt32 constraintIndex,
                            UInt32 bodyIndexA,
                            TPhysicsBodyType typeA,
                            UInt32 bodyIndexB,
                            TPhysicsBodyType typeB,
                            UInt8 preferredColor = 0xFFU );

    UInt32 GetColorConstraintCount( UInt32 color ) const;
    const GUCEF::vector< UInt32 >& GetColorConstraints( UInt32 color ) const;

    UInt32 GetActiveColorCount( void ) const;
    UInt32 GetOverflowCount( void ) const;
    UInt32 GetTotalConstraintCount( void ) const;

    /** Verifies no colour in [0, 23] contains two constraints sharing a dynamic body */
    bool Validate( const GUCEF::vector< UInt32 >& bodyA,
                   const GUCEF::vector< TPhysicsBodyType >& typeA,
                   const GUCEF::vector< UInt32 >& bodyB,
                   const GUCEF::vector< TPhysicsBodyType >& typeB ) const;

    private:

    bool IsBodyInColor( UInt32 color, UInt32 bodyIndex ) const;
    void SetBodyInColor( UInt32 color, UInt32 bodyIndex );

    GUCEF::vector< UInt64 > m_colorBodyBits[ MaxColors ];
    GUCEF::vector< UInt32 > m_colorConstraints[ ColorBucketCount ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTCONSTRAINTGRAPH_H ? */
