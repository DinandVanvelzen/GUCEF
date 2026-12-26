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

#ifndef GUCEF_PHYSICS_CTPHYSICSWATERQUERYINTERFACE_H
#define GUCEF_PHYSICS_CTPHYSICSWATERQUERYINTERFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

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

/** Batch-oriented coarse water surface query interface (design §22.2) */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsWaterQueryInterface
{
    public:

    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;

    virtual ~CTPhysicsWaterQueryInterface() {}

    virtual void SampleBatch( const TPosVector3* positions,
                              UInt32 count,
                              TPosition* outHeights,
                              TVector3* outNormals,
                              TVector3* outFlowVelocities ) const = 0;
};

/*-------------------------------------------------------------------------*/

/** Flat infinite horizontal water plane with uniform flow velocity */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsWaterPlaneQuery : public CTPhysicsWaterQueryInterface< T, TPosition >
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;

    CTPhysicsWaterPlaneQuery( const TPosition& waterHeight = MATH::CTNumericTraits< TPosition >::Zero(),
                              const TVector3& flowVelocity = TVector3() )
        : m_waterHeight( waterHeight )
        , m_flowVelocity( flowVelocity )
    {
    }

    virtual ~CTPhysicsWaterPlaneQuery() GUCEF_VIRTUAL_OVERRIDE {}

    void SetWaterHeight( const TPosition& height ) { m_waterHeight = height; }
    const TPosition& GetWaterHeight( void ) const { return m_waterHeight; }
    void SetFlowVelocity( const TVector3& flow ) { m_flowVelocity = flow; }
    const TVector3& GetFlowVelocity( void ) const { return m_flowVelocity; }

    virtual void SampleBatch( const TPosVector3*,
                              UInt32 count,
                              TPosition* outHeights,
                              TVector3* outNormals,
                              TVector3* outFlowVelocities ) const GUCEF_VIRTUAL_OVERRIDE
    {
        const TVector3 up( TMathTraits::Zero(), TMathTraits::One(), TMathTraits::Zero() );
        for ( UInt32 i = 0; i < count; ++i )
        {
            if ( GUCEF_NULL != outHeights ) outHeights[ i ] = m_waterHeight;
            if ( GUCEF_NULL != outNormals ) outNormals[ i ] = up;
            if ( GUCEF_NULL != outFlowVelocities ) outFlowVelocities[ i ] = m_flowVelocity;
        }
    }

    private:

    TPosition m_waterHeight;
    TVector3 m_flowVelocity;
};

/*-------------------------------------------------------------------------*/

/** Bilinear heightfield water sampler with central-difference analytical normals */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsWaterHeightFieldQuery : public CTPhysicsWaterQueryInterface< T, TPosition >
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;

    CTPhysicsWaterHeightFieldQuery( void )
        : m_gridWidth( 0U )
        , m_gridDepth( 0U )
        , m_cellSize( TMathTraits::One() )
        , m_originX( MATH::CTNumericTraits< TPosition >::Zero() )
        , m_originZ( MATH::CTNumericTraits< TPosition >::Zero() )
        , m_flowVelocity()
        , m_heights()
    {
    }

    virtual ~CTPhysicsWaterHeightFieldQuery() GUCEF_VIRTUAL_OVERRIDE {}

    void SetGrid( UInt32 width, UInt32 depth, const T& cellSize, const TPosition& originX, const TPosition& originZ, const GUCEF::vector< T >& heights )
    {
        m_gridWidth = width;
        m_gridDepth = depth;
        m_cellSize = cellSize;
        m_originX = originX;
        m_originZ = originZ;
        m_heights = heights;
    }

    void SetFlowVelocity( const TVector3& flow ) { m_flowVelocity = flow; }

    virtual void SampleBatch( const TPosVector3* positions,
                              UInt32 count,
                              TPosition* outHeights,
                              TVector3* outNormals,
                              TVector3* outFlowVelocities ) const GUCEF_VIRTUAL_OVERRIDE
    {
        const T zero = TMathTraits::Zero();
        const T one = TMathTraits::One();
        const TVector3 up( zero, one, zero );
        if ( m_gridWidth < 2U || m_gridDepth < 2U || m_heights.size() < static_cast< size_t >( m_gridWidth * m_gridDepth ) || m_cellSize <= zero )
        {
            for ( UInt32 i = 0; i < count; ++i )
            {
                if ( GUCEF_NULL != outHeights ) outHeights[ i ] = MATH::CTNumericTraits< TPosition >::Zero();
                if ( GUCEF_NULL != outNormals ) outNormals[ i ] = up;
                if ( GUCEF_NULL != outFlowVelocities ) outFlowVelocities[ i ] = m_flowVelocity;
            }
            return;
        }

        const TPosition maxX = static_cast< TPosition >( m_gridWidth - 1U );
        const TPosition maxZ = static_cast< TPosition >( m_gridDepth - 1U );
        const TPosition cellPos = static_cast< TPosition >( m_cellSize );
        const TPosition zeroPos = MATH::CTNumericTraits< TPosition >::Zero();

        for ( UInt32 i = 0; i < count; ++i )
        {
            TPosition fx = ( positions[ i ].x - m_originX ) / cellPos;
            TPosition fz = ( positions[ i ].z - m_originZ ) / cellPos;
            if ( fx < zeroPos ) fx = zeroPos;
            if ( fx > maxX ) fx = maxX;
            if ( fz < zeroPos ) fz = zeroPos;
            if ( fz > maxZ ) fz = maxZ;

            UInt32 x0 = static_cast< UInt32 >( static_cast< Int32 >( CTPhysicsKindTraits< TPosition >::ToFloat64( fx ) ) );
            UInt32 z0 = static_cast< UInt32 >( static_cast< Int32 >( CTPhysicsKindTraits< TPosition >::ToFloat64( fz ) ) );
            if ( x0 >= m_gridWidth - 1U ) x0 = m_gridWidth - 2U;
            if ( z0 >= m_gridDepth - 1U ) z0 = m_gridDepth - 2U;
            const T tx = static_cast< T >( fx - static_cast< TPosition >( x0 ) );
            const T tz = static_cast< T >( fz - static_cast< TPosition >( z0 ) );

            const T h00 = m_heights[ z0 * m_gridWidth + x0 ];
            const T h10 = m_heights[ z0 * m_gridWidth + ( x0 + 1U ) ];
            const T h01 = m_heights[ ( z0 + 1U ) * m_gridWidth + x0 ];
            const T h11 = m_heights[ ( z0 + 1U ) * m_gridWidth + ( x0 + 1U ) ];
            const T hx0 = h00 + ( h10 - h00 ) * tx;
            const T hx1 = h01 + ( h11 - h01 ) * tx;
            const T h = hx0 + ( hx1 - hx0 ) * tz;

            if ( GUCEF_NULL != outHeights )
                outHeights[ i ] = static_cast< TPosition >( h );
            if ( GUCEF_NULL != outNormals )
            {
                const T dhdx = ( ( h10 - h00 ) * ( one - tz ) + ( h11 - h01 ) * tz ) / m_cellSize;
                const T dhdz = ( ( h01 - h00 ) * ( one - tx ) + ( h11 - h10 ) * tx ) / m_cellSize;
                outNormals[ i ] = TVector3( -dhdx, one, -dhdz ).Normalized();
            }
            if ( GUCEF_NULL != outFlowVelocities )
                outFlowVelocities[ i ] = m_flowVelocity;
        }
    }

    private:

    UInt32 m_gridWidth;
    UInt32 m_gridDepth;
    T m_cellSize;
    TPosition m_originX;
    TPosition m_originZ;
    TVector3 m_flowVelocity;
    GUCEF::vector< T > m_heights;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSWATERQUERYINTERFACE_H ? */
