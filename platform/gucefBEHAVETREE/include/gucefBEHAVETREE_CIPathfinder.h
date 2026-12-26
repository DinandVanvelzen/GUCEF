/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CIPATHFINDER_H
#define GUCEF_BEHAVETREE_CIPATHFINDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_CTRANDOMSTREAM_H
#include "gucefMATH_CTRandomStream.h"
#define GUCEF_MATH_CTRANDOMSTREAM_H
#endif /* GUCEF_MATH_CTRANDOMSTREAM_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: annotated path waypoint carrying off-mesh link and area metadata
struct SBehavePathWaypoint
{
    enum { InvalidLinkId = 0xFFFFFFFFU };

    MATH::TFloat32Vector3D position;
    bool isOffMeshLinkStart;
    bool isOffMeshLinkEnd;
    UInt32 offMeshLinkId;
    UInt32 offMeshUserTag;
    UInt32 areaFlags;

    SBehavePathWaypoint( void )
        : position( 0.0f, 0.0f, 0.0f )
        , isOffMeshLinkStart( false )
        , isOffMeshLinkEnd( false )
        , offMeshLinkId( InvalidLinkId )
        , offMeshUserTag( 0U )
        , areaFlags( 1U )
    {
    }

    explicit SBehavePathWaypoint( const MATH::TFloat32Vector3D& pos )
        : position( pos )
        , isOffMeshLinkStart( false )
        , isOffMeshLinkEnd( false )
        , offMeshLinkId( InvalidLinkId )
        , offMeshUserTag( 0U )
        , areaFlags( 1U )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Decouples gucefBEHAVETREE path-following, crowd management, and EQS path queries
 *  from any concrete spatial representation (e.g., gucefGEOMETRY::CWalkableMesh or CPathGrid2D).
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CIPathfinder
{
    public:

    CIPathfinder( void ) {}
    virtual ~CIPathfinder() {}

    virtual bool FindPath( const MATH::TFloat32Vector3D& from,
                           const MATH::TFloat32Vector3D& to,
                           const CString& filterClass,
                           bool allowPartialPath,
                           GUCEF::vector< MATH::TFloat32Vector3D >& outWaypoints,
                           bool& outIsPartial ) const = 0;

    virtual bool FindDetailedPath( const MATH::TFloat32Vector3D& from,
                                   const MATH::TFloat32Vector3D& to,
                                   const CString& filterClass,
                                   bool allowPartialPath,
                                   GUCEF::vector< SBehavePathWaypoint >& outWaypoints,
                                   bool& outIsPartial ) const
    {
        outWaypoints.clear();
        GUCEF::vector< MATH::TFloat32Vector3D > plain;
        if ( !FindPath( from, to, filterClass, allowPartialPath, plain, outIsPartial ) )
            return false;
        outWaypoints.reserve( plain.size() );
        for ( size_t i = 0U; i < plain.size(); ++i )
            outWaypoints.push_back( SBehavePathWaypoint( plain[ i ] ) );
        return !outWaypoints.empty();
    }

    virtual bool ProjectPoint( const MATH::TFloat32Vector3D& point,
                               const CString& filterClass,
                               MATH::TFloat32Vector3D& outProjected ) const = 0;

    virtual bool PathExists( const MATH::TFloat32Vector3D& from,
                             const MATH::TFloat32Vector3D& to,
                             const CString& filterClass ) const = 0;

    virtual bool PathLength( const MATH::TFloat32Vector3D& from,
                             const MATH::TFloat32Vector3D& to,
                             const CString& filterClass,
                             Float32& outLength ) const = 0;

    virtual bool HasLineOfSight( const MATH::TFloat32Vector3D& from,
                                 const MATH::TFloat32Vector3D& to,
                                 const CString& filterClass ) const = 0;

    virtual bool FindRandomReachablePoint( const MATH::TFloat32Vector3D& origin,
                                           Float32 radius,
                                           const CString& filterClass,
                                           MATH::CRandomStream& rng,
                                           MATH::TFloat32Vector3D& outPoint ) const
    {
        (void) origin;
        (void) radius;
        (void) filterClass;
        (void) rng;
        (void) outPoint;
        return false;
    }

    virtual bool GetDistanceToWall( const MATH::TFloat32Vector3D& point,
                                    Float32 maxRadius,
                                    const CString& filterClass,
                                    Float32& outDistance,
                                    MATH::TFloat32Vector3D& outHitPos ) const
    {
        (void) point;
        (void) maxRadius;
        (void) filterClass;
        (void) outDistance;
        (void) outHitPos;
        return false;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace BEHAVETREE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CIPATHFINDER_H ? */
