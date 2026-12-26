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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefPHYSICS_CPhysicsBackendCapabilities.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsBackendCapabilities::CPhysicsBackendCapabilities( void )
    : m_supportedKindPairs( PHYSICSKINDPAIR_NONE )
    , m_supports3D( false )
    , m_supports2D( false )
    , m_determinismF32( PHYSICSDETERMINISM_NONE )
    , m_determinismF64( PHYSICSDETERMINISM_NONE )
    , m_determinismFixed( PHYSICSDETERMINISM_NONE )
    , m_supportedShapeMask( 0U )
    , m_supportedJointMask( 0U )
    , m_featureFlags( PHYSICSFEATURE_NONE )
    , m_maxLayers( 0U )
    , m_supportsMultithreading( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsBackendCapabilities::CPhysicsBackendCapabilities( const CPhysicsBackendCapabilities& src )
    : m_supportedKindPairs( src.m_supportedKindPairs )
    , m_supports3D( src.m_supports3D )
    , m_supports2D( src.m_supports2D )
    , m_determinismF32( src.m_determinismF32 )
    , m_determinismF64( src.m_determinismF64 )
    , m_determinismFixed( src.m_determinismFixed )
    , m_supportedShapeMask( src.m_supportedShapeMask )
    , m_supportedJointMask( src.m_supportedJointMask )
    , m_featureFlags( src.m_featureFlags )
    , m_maxLayers( src.m_maxLayers )
    , m_supportsMultithreading( src.m_supportsMultithreading )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsBackendCapabilities::~CPhysicsBackendCapabilities()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsBackendCapabilities&
CPhysicsBackendCapabilities::operator=( const CPhysicsBackendCapabilities& src )
{
    if ( this != &src )
    {
        m_supportedKindPairs = src.m_supportedKindPairs;
        m_supports3D = src.m_supports3D;
        m_supports2D = src.m_supports2D;
        m_determinismF32 = src.m_determinismF32;
        m_determinismF64 = src.m_determinismF64;
        m_determinismFixed = src.m_determinismFixed;
        m_supportedShapeMask = src.m_supportedShapeMask;
        m_supportedJointMask = src.m_supportedJointMask;
        m_featureFlags = src.m_featureFlags;
        m_maxLayers = src.m_maxLayers;
        m_supportsMultithreading = src.m_supportsMultithreading;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsBackendCapabilities::Clear( void )
{
    *this = CPhysicsBackendCapabilities();
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsBackendCapabilities::SupportsFeature( UInt32 featureFlag ) const
{
    return ( m_featureFlags & featureFlag ) == featureFlag;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsBackendCapabilities::SupportsKindPair( UInt32 kindPairFlag ) const
{
    return ( m_supportedKindPairs & kindPairFlag ) == kindPairFlag;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsBackendCapabilities::SupportsShape( TPhysicsShapeType shapeType ) const
{
    if ( shapeType <= PHYSICSSHAPE_UNKNOWN || shapeType >= PHYSICSSHAPE_COUNT )
        return false;
    return 0U != ( m_supportedShapeMask & ( 1U << static_cast< UInt32 >( shapeType ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsBackendCapabilities::SupportsJoint( TPhysicsJointType jointType ) const
{
    if ( jointType <= PHYSICSJOINT_UNKNOWN || jointType >= PHYSICSJOINT_COUNT )
        return false;
    return 0U != ( m_supportedJointMask & ( 1U << static_cast< UInt32 >( jointType ) ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
