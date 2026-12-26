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

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#include "gucefPHYSICS_CTPhysicsForceFieldManager.h"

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

template < typename T, typename TPosition >
CTPhysicsForceFieldManager< T, TPosition >::CTPhysicsForceFieldManager( void )
    : m_fields()
    , m_sortedIndices()
    , m_prevOverlaps()
    , m_currOverlaps()
    , m_nextFieldId( 1U )
{
}

template < typename T, typename TPosition >
CTPhysicsForceFieldManager< T, TPosition >::~CTPhysicsForceFieldManager()
{
}

template < typename T, typename TPosition >
void
CTPhysicsForceFieldManager< T, TPosition >::Clear( void )
{
    m_fields.clear();
    m_sortedIndices.clear();
    m_prevOverlaps.clear();
    m_currOverlaps.clear();
}

template < typename T, typename TPosition >
void
CTPhysicsForceFieldManager< T, TPosition >::RebuildSortOrder( void )
{
    const UInt32 n = static_cast< UInt32 >( m_fields.size() );
    m_sortedIndices.resize( static_cast< size_t >( n ) );
    for ( UInt32 i = 0; i < n; ++i )
        m_sortedIndices[ i ] = i;

    /* Deterministic insertion sort by (priority ascending, fieldId ascending) */
    for ( UInt32 i = 1U; i < n; ++i )
    {
        const UInt32 keyIdx = m_sortedIndices[ i ];
        const Int32 keyPrio = m_fields[ keyIdx ].GetDesc().m_priority;
        const UInt32 keyId = m_fields[ keyIdx ].GetFieldId();
        Int32 j = static_cast< Int32 >( i ) - 1;
        while ( j >= 0 )
        {
            const UInt32 curIdx = m_sortedIndices[ static_cast< size_t >( j ) ];
            const Int32 curPrio = m_fields[ curIdx ].GetDesc().m_priority;
            const UInt32 curId = m_fields[ curIdx ].GetFieldId();
            const bool greater = ( curPrio > keyPrio ) || ( curPrio == keyPrio && curId > keyId );
            if ( !greater )
                break;
            m_sortedIndices[ static_cast< size_t >( j + 1 ) ] = curIdx;
            --j;
        }
        m_sortedIndices[ static_cast< size_t >( j + 1 ) ] = keyIdx;
    }
}

template < typename T, typename TPosition >
UInt32
CTPhysicsForceFieldManager< T, TPosition >::AddField( const TDesc& desc )
{
    const UInt32 id = m_nextFieldId++;
    m_fields.push_back( TField( id, desc ) );
    RebuildSortOrder();
    return id;
}

template < typename T, typename TPosition >
bool
CTPhysicsForceFieldManager< T, TPosition >::RemoveField( UInt32 fieldId )
{
    for ( size_t i = 0; i < m_fields.size(); ++i )
    {
        if ( m_fields[ i ].GetFieldId() == fieldId )
        {
            m_fields.erase( m_fields.begin() + static_cast< ptrdiff_t >( i ) );
            RebuildSortOrder();
            return true;
        }
    }
    return false;
}

template < typename T, typename TPosition >
typename CTPhysicsForceFieldManager< T, TPosition >::TField*
CTPhysicsForceFieldManager< T, TPosition >::FindField( UInt32 fieldId )
{
    for ( size_t i = 0; i < m_fields.size(); ++i )
        if ( m_fields[ i ].GetFieldId() == fieldId )
            return &m_fields[ i ];
    return GUCEF_NULL;
}

template < typename T, typename TPosition >
const typename CTPhysicsForceFieldManager< T, TPosition >::TField*
CTPhysicsForceFieldManager< T, TPosition >::FindField( UInt32 fieldId ) const
{
    for ( size_t i = 0; i < m_fields.size(); ++i )
        if ( m_fields[ i ].GetFieldId() == fieldId )
            return &m_fields[ i ];
    return GUCEF_NULL;
}

template < typename T, typename TPosition >
void
CTPhysicsForceFieldManager< T, TPosition >::EvaluateAtPoint( const TPosVector3& worldPos,
                                                             const TVector3& bodyVelocity,
                                                             UInt64 layerMask,
                                                             TSample& outSample ) const
{
    outSample = TSample();
    for ( size_t i = 0; i < m_sortedIndices.size(); ++i )
    {
        const TField& f = m_fields[ m_sortedIndices[ i ] ];
        if ( 0ULL == ( f.GetDesc().m_layerMask & layerMask ) )
            continue;
        f.EvaluatePoint( worldPos, bodyVelocity, outSample );
    }
}

template < typename T, typename TPosition >
void
CTPhysicsForceFieldManager< T, TPosition >::ApplyToWorld( TWorld& world,
                                                          const GUCEF::vector< SPhysicsObjectId >& bodyIds,
                                                          UInt64 defaultLayerMask,
                                                          GUCEF::vector< SPhysicsAreaEventRecord >& outEvents,
                                                          GUCEF::vector< T >* outBodyStrains )
{
    outEvents.clear();
    m_currOverlaps.clear();
    if ( GUCEF_NULL != outBodyStrains )
        outBodyStrains->assign( bodyIds.size(), MATH::CTNumericTraits< T >::Zero() );

    const TVector3 worldGravity = world.GetSettings().GetGravity();

    for ( size_t b = 0; b < bodyIds.size(); ++b )
    {
        const SPhysicsObjectId id = bodyIds[ b ];
        if ( !id.IsValid() )
            continue;

        const MATH::CTTransform3D< T, TPosition > xf = world.GetBodyTransform( id );
        const TVector3 vel = world.GetBodyLinearVelocity( id );
        TSample sample;

        for ( size_t fi = 0; fi < m_sortedIndices.size(); ++fi )
        {
            const TField& f = m_fields[ m_sortedIndices[ fi ] ];
            if ( 0ULL == ( f.GetDesc().m_layerMask & defaultLayerMask ) )
                continue;
            if ( f.EvaluatePoint( xf.position, vel, sample ) )
            {
                const UInt64 key = ( static_cast< UInt64 >( f.GetFieldId() ) << 32 ) | static_cast< UInt64 >( id.index );
                m_currOverlaps.push_back( key );
            }
        }

        if ( sample.force.GetSquaredLength() > MATH::CTNumericTraits< T >::Zero() )
            world.AddBodyForce( id, sample.force );
        if ( sample.torque.GetSquaredLength() > MATH::CTNumericTraits< T >::Zero() )
            world.AddBodyTorque( id, sample.torque );
        if ( sample.hasGravityOverride )
        {
            const CTMassProperties< T > mp = world.GetBodyMassProperties( id );
            if ( mp.m_mass > MATH::CTNumericTraits< T >::Zero() )
                world.AddBodyForce( id, ( sample.gravityOverride - worldGravity ) * mp.m_mass );
        }
        if ( sample.hasDampingOverride )
        {
            world.SetBodyLinearDamping( id, sample.linearDampingOverride );
            world.SetBodyAngularDamping( id, sample.angularDampingOverride );
        }
        if ( sample.forceWake )
            world.WakeBody( id );
        else if ( sample.forceSleep )
            world.PutBodyToSleep( id );

        if ( GUCEF_NULL != outBodyStrains )
            ( *outBodyStrains )[ b ] = sample.strain;
    }

    /* Deterministic insertion sort on m_currOverlaps */
    for ( size_t i = 1U; i < m_currOverlaps.size(); ++i )
    {
        const UInt64 key = m_currOverlaps[ i ];
        Int64 j = static_cast< Int64 >( i ) - 1;
        while ( j >= 0 && m_currOverlaps[ static_cast< size_t >( j ) ] > key )
        {
            m_currOverlaps[ static_cast< size_t >( j + 1 ) ] = m_currOverlaps[ static_cast< size_t >( j ) ];
            --j;
        }
        m_currOverlaps[ static_cast< size_t >( j + 1 ) ] = key;
    }

    /* Diff sorted overlap lists to emit exact ENTER / EXIT area events */
    size_t iPrev = 0U;
    size_t iCurr = 0U;
    while ( iPrev < m_prevOverlaps.size() || iCurr < m_currOverlaps.size() )
    {
        if ( iCurr < m_currOverlaps.size() && ( iPrev >= m_prevOverlaps.size() || m_currOverlaps[ iCurr ] < m_prevOverlaps[ iPrev ] ) )
        {
            const UInt64 key = m_currOverlaps[ iCurr++ ];
            SPhysicsAreaEventRecord ev;
            ev.fieldId = static_cast< UInt32 >( key >> 32 );
            ev.bodyId = SPhysicsObjectId::Make( static_cast< UInt32 >( key & 0xFFFFFFFFULL ), 1U );
            ev.eventType = PHYSICSAREA_ENTER;
            outEvents.push_back( ev );
        }
        else if ( iPrev < m_prevOverlaps.size() && ( iCurr >= m_currOverlaps.size() || m_prevOverlaps[ iPrev ] < m_currOverlaps[ iCurr ] ) )
        {
            const UInt64 key = m_prevOverlaps[ iPrev++ ];
            SPhysicsAreaEventRecord ev;
            ev.fieldId = static_cast< UInt32 >( key >> 32 );
            ev.bodyId = SPhysicsObjectId::Make( static_cast< UInt32 >( key & 0xFFFFFFFFULL ), 1U );
            ev.eventType = PHYSICSAREA_EXIT;
            outEvents.push_back( ev );
        }
        else
        {
            ++iPrev;
            ++iCurr;
        }
    }

    m_prevOverlaps = m_currOverlaps;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsForceFieldManager< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsForceFieldManager< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsForceFieldManager< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsForceFieldManager< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
