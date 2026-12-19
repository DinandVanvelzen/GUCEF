/*
 *  animpluginOGRE: attaches the hair strands of a groom to an entity and keeps them on the skin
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

#include <string.h>

#include "OgreEntity.h"
#include "OgreMesh.h"
#include "OgreCamera.h"
#include "OgreSkeletonInstance.h"
#include "OgreBone.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "animpluginOGRE_COgreHairAttacher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The name a mesh is compared by, in lowercase without folders and extension: a document has the name of the mesh, the entity that of its file */
CORE::CString
MeshKey( const CORE::CString& name )
{GUCEF_TRACE;

    const Int32 slash = name.HasChar( '/', false );
    const CORE::CString key = ( slash < 0 ? name : name.SubstrFromRange( (UInt32) slash + 1, name.Length() ) ).Lowercase();
    return key.EndsWith( ".mesh" ) ? key.SubstrFromRange( 0, key.Length() - 5 ) : key;
}

}

/*-------------------------------------------------------------------------*/

COgreHairAttacher::COgreHairAttacher( void )
    : m_entity( GUCEF_NULL )
    , m_definition()
    , m_handles()
    , m_nodeBone( -1 )
    , m_groups()
    , m_states()
    , m_matrices()
    , m_lod( 0 )
    , m_revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreHairAttacher::~COgreHairAttacher()
{GUCEF_TRACE;

    Unbind();
}

/*-------------------------------------------------------------------------*/

bool
COgreHairAttacher::Bind( Ogre::Entity& entity, const ANIMATION::CHairStrandsDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    Unbind();
    if ( !definition.IsValid( problem ) )
    {
        problem = "the groom is not valid: " + problem;
        return false;
    }
    const ANIMATION::CHairStrandsDefinition::SContent& content = definition.GetContent();
    if ( definition.IsBound() )
    {
        const Ogre::MeshPtr& mesh = entity.getMesh();
        if ( !entity.hasSkeleton() )
        {
            problem = "the groom \"" + content.name + "\" is bound to a skinned mesh, the entity " + CORE::CString( entity.getName().c_str() ) + " has no skeleton";
            return false;
        }
        if ( !content.bindMesh.IsNULLOrEmpty() && MeshKey( content.bindMesh ) != MeshKey( CORE::CString( mesh->getName().c_str() ) ) )
        {
            problem = "the groom \"" + content.name + "\" is bound to the mesh \"" + content.bindMesh + "\", the entity " + CORE::CString( entity.getName().c_str() ) + " shows \"" + CORE::CString( mesh->getName().c_str() ) + "\"";
            return false;
        }
    }

    TInt32Vector handles( content.boneNames.size(), -1 );
    Ogre::SkeletonInstance* instance = entity.hasSkeleton() ? entity.getSkeleton() : GUCEF_NULL;
    for ( size_t b=0; b<content.boneNames.size(); ++b )
    {
        const Ogre::String name = content.boneNames[ b ].STL_String();
        if ( GUCEF_NULL == instance || !instance->hasBone( name ) )
        {
            problem = "the groom \"" + content.name + "\" is skinned to the joint \"" + content.boneNames[ b ] + "\", which the skeleton of the entity " + CORE::CString( entity.getName().c_str() ) + " lacks";
            return false;
        }
        handles[ b ] = (Int32) instance->getBone( name )->getHandle();
    }
    m_nodeBone = -1;
    if ( GUCEF_NULL != instance && !content.nodeName.IsNULLOrEmpty() && instance->hasBone( content.nodeName.STL_String() ) )
        m_nodeBone = (Int32) instance->getBone( content.nodeName.STL_String() )->getHandle();

    m_definition = definition;
    m_handles = handles;
    m_entity = &entity;
    m_matrices.assign( GUCEF_NULL != instance ? instance->getNumBones() : 0, Ogre::Affine3::IDENTITY );
    m_lod = 0;
    if ( !SelectLod( 0 ) )
    {
        problem = "the groom \"" + content.name + "\" has no level 0";
        Unbind();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreHairAttacher::Unbind( void )
{GUCEF_TRACE;

    m_entity = GUCEF_NULL;
    m_groups.clear();
    m_states.clear();
    m_handles.clear();
    m_matrices.clear();
    m_nodeBone = -1;
    m_lod = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreHairAttacher::IsBound( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CHairStrandsDefinition&
COgreHairAttacher::GetDefinition( void ) const
{GUCEF_TRACE;

    return m_definition;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairAttacher::GetLodCount( void ) const
{GUCEF_TRACE;

    const size_t count = m_definition.GetContent().lods.size();
    return count > 0 ? (UInt32) count : 1;
}

/*-------------------------------------------------------------------------*/

bool
COgreHairAttacher::SelectLod( UInt32 lod )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity || lod >= GetLodCount() )
        return false;
    const ANIMATION::CHairStrandsDefinition::SContent& content = m_definition.GetContent();
    const bool hasLods = !content.lods.empty();
    const bool isVisible = !hasLods || content.lods[ lod ].visible;
    const Float32 thickness = hasLods ? content.lods[ lod ].thicknessScale : 1.0f;

    m_groups.assign( content.groups.size(), SGroupStrands() );
    m_states.assign( content.groups.size(), SGroupState() );
    for ( UInt32 g=0; g<content.groups.size(); ++g )
    {
        const ANIMATION::CHairStrandsDefinition::SGroup& group = content.groups[ g ];
        SGroupStrands& out = m_groups[ g ];
        SGroupState& state = m_states[ g ];
        out.name = group.name;
        out.material = group.material;
        if ( !isVisible )
            continue;
        TUInt32Vector strands;
        if ( hasLods )
            m_definition.GetLodStrands( g, lod, strands );
        else
            m_definition.GetDrawnStrands( g, strands );
        for ( size_t k=0; k<strands.size(); ++k )
        {
            const UInt32 strand = strands[ k ];
            const UInt32 first = group.strandFirstPoint[ strand ];
            const UInt32 count = group.strandPointCount[ strand ];
            TUInt32Vector kept;
            if ( hasLods )
                m_definition.GetLodStrandPoints( g, strand, lod, kept );
            else
                for ( UInt32 p=0; p<count; ++p )
                    kept.push_back( first + p );
            out.strandFirstPoint.push_back( (UInt32) state.sourcePoints.size() );
            out.strandPointCount.push_back( (UInt32) kept.size() );
            out.sourceStrand.push_back( strand );
            if ( !group.rootUVs.empty() )
            {
                out.rootUVs.push_back( group.rootUVs[ (size_t) strand * 2 ] );
                out.rootUVs.push_back( group.rootUVs[ (size_t) strand * 2 + 1 ] );
            }
            for ( size_t i=0; i<kept.size(); ++i )
            {
                const UInt32 point = kept[ i ];
                const Float32 along = count > 1 ? (Float32) ( point - first ) / (Float32) ( count - 1 ) : 0.0f;
                Float32 width = group.width;
                if ( !group.widthOverride && !group.widths.empty() )
                    width = group.widths[ point ];
                out.widths.push_back( width * ( group.rootScale + ( group.tipScale - group.rootScale ) * along ) * thickness );
                if ( !group.colours.empty() )
                {
                    out.colours.push_back( group.colours[ (size_t) point * 3 ] );
                    out.colours.push_back( group.colours[ (size_t) point * 3 + 1 ] );
                    out.colours.push_back( group.colours[ (size_t) point * 3 + 2 ] );
                }
                state.sourcePoints.push_back( point );
                state.strandOfPoint.push_back( (UInt32) k );
            }
        }
        out.points.assign( state.sourcePoints.size() * 3, 0.0f );
        state.matrices.assign( strands.size() * 12, 0.0f );
    }
    m_lod = lod;
    return Update();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairAttacher::GetSelectedLod( void ) const
{GUCEF_TRACE;

    return m_lod;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairAttacher::ChooseLod( const ANIMATION::CHairStrandsDefinition& definition, Float32 projectedSize )
{GUCEF_TRACE;

    const GUCEF::vector< ANIMATION::CHairStrandsDefinition::SLod >& lods = definition.GetContent().lods;
    UInt32 chosen = 0;
    for ( UInt32 l=0; l<lods.size(); ++l )
        if ( lods[ l ].screenSize >= projectedSize )
            chosen = l;
    return chosen;
}

/*-------------------------------------------------------------------------*/

Float32
COgreHairAttacher::GetProjectedSize( const Ogre::Entity& entity, const Ogre::Camera& camera )
{GUCEF_TRACE;

    const Ogre::Sphere sphere = entity.getWorldBoundingSphere();
    const Float32 distance = (Float32) camera.getDerivedPosition().distance( sphere.getCenter() );
    const Float32 radius = (Float32) sphere.getRadius();
    const Float32 tangent = (Float32) Ogre::Math::Tan( camera.getFOVy() * 0.5f );
    if ( distance <= radius || tangent <= 0.0f )
        return 1.0e30f;
    return radius / ( distance * tangent );
}

/*-------------------------------------------------------------------------*/

bool
COgreHairAttacher::UpdateLod( const Ogre::Camera& camera )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return false;
    const UInt32 lod = ChooseLod( m_definition, GetProjectedSize( *m_entity, camera ) );
    return lod == m_lod || SelectLod( lod );
}

/*-------------------------------------------------------------------------*/

bool
COgreHairAttacher::Update( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return false;
    if ( m_entity->hasSkeleton() && !m_matrices.empty() )
    {
        m_entity->_updateSkeleton();
        m_entity->getSkeleton()->_getBoneMatrices( &m_matrices[ 0 ] );
    }
    const ANIMATION::CHairStrandsDefinition::SContent& content = m_definition.GetContent();
    for ( UInt32 g=0; g<content.groups.size(); ++g )
    {
        const ANIMATION::CHairStrandsDefinition::SGroup& group = content.groups[ g ];
        SGroupStrands& out = m_groups[ g ];
        SGroupState& state = m_states[ g ];
        const bool isBound = !group.bindJoints.empty();
        for ( size_t k=0; k<out.sourceStrand.size(); ++k )
        {
            Float32* matrix = &state.matrices[ k * 12 ];
            memset( matrix, 0, 12 * sizeof( Float32 ) );
            Float32 total = 0.0f;
            if ( isBound )
            {
                const UInt32 strand = out.sourceStrand[ k ];
                for ( UInt32 j=0; j<group.bindInfluences; ++j )
                {
                    const size_t at = (size_t) strand * group.bindInfluences + j;
                    const Float32 weight = group.bindWeights[ at ];
                    const Int32 handle = m_handles[ group.bindJoints[ at ] ];
                    if ( 0.0f == weight || handle < 0 || (size_t) handle >= m_matrices.size() )
                        continue;
                    const Ogre::Affine3& m = m_matrices[ handle ];
                    for ( UInt32 r=0; r<3; ++r )
                        for ( UInt32 c=0; c<4; ++c )
                            matrix[ r * 4 + c ] += weight * (Float32) m[ r ][ c ];
                    total += weight;
                }
            }
            else
            if ( m_nodeBone >= 0 && (size_t) m_nodeBone < m_matrices.size() )
            {
                const Ogre::Affine3& m = m_matrices[ m_nodeBone ];
                for ( UInt32 r=0; r<3; ++r )
                    for ( UInt32 c=0; c<4; ++c )
                        matrix[ r * 4 + c ] = (Float32) m[ r ][ c ];
                total = 1.0f;
            }
            if ( 0.0f == total )
            {
                // no influence: the strand stays where it was authored
                matrix[ 0 ] = 1.0f; matrix[ 5 ] = 1.0f; matrix[ 10 ] = 1.0f;
            }
        }
        for ( size_t i=0; i<state.sourcePoints.size(); ++i )
        {
            const Float32* p = &group.points[ (size_t) state.sourcePoints[ i ] * 3 ];
            const Float32* m = &state.matrices[ (size_t) state.strandOfPoint[ i ] * 12 ];
            Float32* q = &out.points[ i * 3 ];
            for ( UInt32 r=0; r<3; ++r )
                q[ r ] = m[ r * 4 ] * p[ 0 ] + m[ r * 4 + 1 ] * p[ 1 ] + m[ r * 4 + 2 ] * p[ 2 ] + m[ r * 4 + 3 ];
        }
    }
    ++m_revision;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairAttacher::GetGroupCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_groups.size();
}

/*-------------------------------------------------------------------------*/

const COgreHairAttacher::SGroupStrands&
COgreHairAttacher::GetGroup( UInt32 index ) const
{GUCEF_TRACE;

    return m_groups[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairAttacher::GetStrandCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t g=0; g<m_groups.size(); ++g )
        count += (UInt32) m_groups[ g ].sourceStrand.size();
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairAttacher::GetPointCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t g=0; g<m_groups.size(); ++g )
        count += (UInt32) ( m_groups[ g ].points.size() / 3 );
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairAttacher::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
