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

#ifndef GUCEF_PHYSICS_CTPHYSICSRENDERINTERPOLATOR_H
#define GUCEF_PHYSICS_CTPHYSICSRENDERINTERPOLATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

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
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsWorld;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tracks previous and current transforms for subscribed physics bodies so renderers
 *  at arbitrary frame rates can query smooth interpolated poses between fixed steps
 *  (design §4.10, §14.4). Endpoints alpha=0 and alpha=1 return exact stored transforms.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsRenderInterpolator
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef CTPhysicsWorld< T, TPosition > TWorld;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTTransform3D< T, TPosition > TTransform;

    CTPhysicsRenderInterpolator( void );
    CTPhysicsRenderInterpolator( const CTPhysicsRenderInterpolator& src );
    ~CTPhysicsRenderInterpolator();

    CTPhysicsRenderInterpolator& operator=( const CTPhysicsRenderInterpolator& src );

    bool TrackBody( const SPhysicsObjectId& bodyId );
    bool TrackBody( const SPhysicsObjectId& bodyId, const TTransform& initialTransform );
    bool UntrackBody( const SPhysicsObjectId& bodyId );
    void Clear( void );

    UInt32 GetTrackedCount( void ) const { return static_cast< UInt32 >( m_entries.size() ); }
    bool IsTracked( const SPhysicsObjectId& bodyId ) const;

    /** Captures the current world transform for each tracked body, shifting current -> previous */
    void CaptureFromWorld( const TWorld& world );

    /**
     *  Returns the interpolated transform for a tracked body with alpha in [0, 1].
     *  Exact endpoints: alpha <= 0 returns previous transform; alpha >= 1 returns current transform.
     */
    bool GetInterpolatedTransform( const SPhysicsObjectId& bodyId,
                                   const T& alpha,
                                   TTransform& outTransform ) const;

    /** Returns the stored previous and current transforms for diagnostics/tests */
    bool GetStoredTransforms( const SPhysicsObjectId& bodyId,
                              TTransform& outPrev,
                              TTransform& outCurr ) const;

    private:

    // GUCEF_STRUCT_JUSTIFIED: compact tracked-body transform pair entry
    struct SBodyEntry
    {
        SPhysicsObjectId bodyId;
        TTransform prevTransform;
        TTransform currTransform;
        bool hasSample;

        SBodyEntry( void )
            : bodyId( SPhysicsObjectId::Invalid() )
            , prevTransform( TTransform::Identity() )
            , currTransform( TTransform::Identity() )
            , hasSample( false )
        {
        }
    };

    Int32 FindEntryIndex( const SPhysicsObjectId& bodyId ) const;

    GUCEF::vector< SBodyEntry > m_entries;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsRenderInterpolator< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsRenderInterpolator< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsRenderInterpolator< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsRenderInterpolator< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSRENDERINTERPOLATOR_H ? */
