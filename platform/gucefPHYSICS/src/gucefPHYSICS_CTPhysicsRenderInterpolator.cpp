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

#include "gucefPHYSICS_CTPhysicsRenderInterpolator.h"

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
CTPhysicsRenderInterpolator< T, TPosition >::CTPhysicsRenderInterpolator( void )
    : m_entries()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsRenderInterpolator< T, TPosition >::CTPhysicsRenderInterpolator( const CTPhysicsRenderInterpolator& src )
    : m_entries( src.m_entries )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsRenderInterpolator< T, TPosition >::~CTPhysicsRenderInterpolator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsRenderInterpolator< T, TPosition >&
CTPhysicsRenderInterpolator< T, TPosition >::operator=( const CTPhysicsRenderInterpolator& src )
{
    if ( this != &src )
    {
        m_entries = src.m_entries;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
Int32
CTPhysicsRenderInterpolator< T, TPosition >::FindEntryIndex( const SPhysicsObjectId& bodyId ) const
{
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        if ( m_entries[ i ].bodyId == bodyId )
            return static_cast< Int32 >( i );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsRenderInterpolator< T, TPosition >::TrackBody( const SPhysicsObjectId& bodyId )
{
    if ( !bodyId.IsValid() )
        return false;
    if ( FindEntryIndex( bodyId ) >= 0 )
        return true;

    SBodyEntry entry;
    entry.bodyId = bodyId;
    entry.hasSample = false;
    m_entries.push_back( entry );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsRenderInterpolator< T, TPosition >::TrackBody( const SPhysicsObjectId& bodyId,
                                                        const TTransform& initialTransform )
{
    if ( !bodyId.IsValid() )
        return false;

    const Int32 existing = FindEntryIndex( bodyId );
    if ( existing >= 0 )
    {
        m_entries[ existing ].prevTransform = initialTransform;
        m_entries[ existing ].currTransform = initialTransform;
        m_entries[ existing ].hasSample = true;
        return true;
    }

    SBodyEntry entry;
    entry.bodyId = bodyId;
    entry.prevTransform = initialTransform;
    entry.currTransform = initialTransform;
    entry.hasSample = true;
    m_entries.push_back( entry );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsRenderInterpolator< T, TPosition >::UntrackBody( const SPhysicsObjectId& bodyId )
{
    const Int32 idx = FindEntryIndex( bodyId );
    if ( idx < 0 )
        return false;
    m_entries.erase( m_entries.begin() + static_cast< ptrdiff_t >( idx ) );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsRenderInterpolator< T, TPosition >::Clear( void )
{
    m_entries.clear();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsRenderInterpolator< T, TPosition >::IsTracked( const SPhysicsObjectId& bodyId ) const
{
    return FindEntryIndex( bodyId ) >= 0;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsRenderInterpolator< T, TPosition >::CaptureFromWorld( const TWorld& world )
{
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        SBodyEntry& entry = m_entries[ i ];
        if ( GUCEF_NULL == world.FindBody( entry.bodyId ) )
            continue;

        const TTransform xf = world.GetBodyTransform( entry.bodyId );
        if ( !entry.hasSample )
        {
            entry.prevTransform = xf;
            entry.currTransform = xf;
            entry.hasSample = true;
        }
        else
        {
            entry.prevTransform = entry.currTransform;
            entry.currTransform = xf;
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsRenderInterpolator< T, TPosition >::GetInterpolatedTransform( const SPhysicsObjectId& bodyId,
                                                                       const T& alpha,
                                                                       TTransform& outTransform ) const
{
    const Int32 idx = FindEntryIndex( bodyId );
    if ( idx < 0 )
        return false;

    const SBodyEntry& entry = m_entries[ idx ];
    if ( !entry.hasSample )
        return false;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    if ( alpha <= zero )
    {
        outTransform = entry.prevTransform;
        return true;
    }
    if ( alpha >= one )
    {
        outTransform = entry.currTransform;
        return true;
    }

    const TPosition alphaPos = static_cast< TPosition >( alpha );
    const TPosVector3 posDelta = entry.currTransform.position - entry.prevTransform.position;
    outTransform.position = entry.prevTransform.position + posDelta * alphaPos;
    outTransform.rotation = TQuat::Slerp( entry.prevTransform.rotation, entry.currTransform.rotation, alpha );
    const TVector3 scaleDelta = entry.currTransform.scale - entry.prevTransform.scale;
    outTransform.scale = entry.prevTransform.scale + scaleDelta * alpha;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsRenderInterpolator< T, TPosition >::GetStoredTransforms( const SPhysicsObjectId& bodyId,
                                                                  TTransform& outPrev,
                                                                  TTransform& outCurr ) const
{
    const Int32 idx = FindEntryIndex( bodyId );
    if ( idx < 0 || !m_entries[ idx ].hasSample )
        return false;
    outPrev = m_entries[ idx ].prevTransform;
    outCurr = m_entries[ idx ].currTransform;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsRenderInterpolator< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsRenderInterpolator< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsRenderInterpolator< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsRenderInterpolator< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
