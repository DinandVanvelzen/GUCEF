/*
 *  animpluginOGRE: drives the cloth of an entity: solves a cloth definition and draws the resolved vertices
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
#include "OgreSkeletonInstance.h"
#include "OgreBone.h"
#include "OgreSceneNode.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#include "animpluginOGRE_COgreClothDeformer.h"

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

COgreClothDeformer::COgreClothDeformer( void )
    : m_entity( GUCEF_NULL )
    , m_definition()
    , m_skeleton()
    , m_solver()
    , m_renderable()
    , m_subMeshes()
    , m_handles()
    , m_pose()
    , m_matrices()
    , m_skinnedPositions()
    , m_skinnedNormals()
    , m_partPositions()
    , m_partNormals()
    , m_resolvedPositions()
    , m_resolvedNormals()
    , m_isFirstUpdate( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreClothDeformer::~COgreClothDeformer()
{GUCEF_TRACE;

    Unbind();
}

/*-------------------------------------------------------------------------*/

bool
COgreClothDeformer::Bind( Ogre::Entity& entity, const ANIMATION::CClothDefinition& definition, const ANIMATION::TSkeletonDefinitionPtr& skeleton, CORE::CString& problem )
{GUCEF_TRACE;

    Unbind();
    if ( skeleton.IsNULL() || !entity.hasSkeleton() )
    {
        problem = "the entity " + CORE::CString( entity.getName().c_str() ) + " has no skeleton for the cloth";
        return false;
    }
    if ( !definition.IsValid( problem ) )
    {
        problem = "the cloth is not valid: " + problem;
        return false;
    }
    const ANIMATION::CClothDefinition::SContent& content = definition.GetContent();
    const Ogre::MeshPtr& mesh = entity.getMesh();
    if ( !content.renderMesh.IsNULLOrEmpty() && MeshKey( content.renderMesh ) != MeshKey( CORE::CString( mesh->getName().c_str() ) ) )
    {
        problem = "the cloth \"" + content.name + "\" is made for the mesh \"" + content.renderMesh + "\", the entity " + CORE::CString( entity.getName().c_str() ) + " shows \"" + CORE::CString( mesh->getName().c_str() ) + "\"";
        return false;
    }

    COgreClothRenderable::TUInt32Vector subMeshes( content.renderSubMeshes.begin(), content.renderSubMeshes.end() );
    if ( subMeshes.empty() )
        for ( UInt32 s=0; s<mesh->getNumSubMeshes(); ++s )
            subMeshes.push_back( s );
    // the vertices of the cloth are those of the vertex data units: the own vertex data of a submesh, the shared vertex data of the mesh once
    COgreClothRenderable::TUInt32Vector owners;
    COgreClothRenderable::GetVertexDataOwners( *mesh, subMeshes, owners );
    TSubMeshVector parts( owners.size() );
    UInt32 vertexCount = 0;
    for ( size_t s=0; s<owners.size(); ++s )
    {
        if ( !parts[ s ].Read( *mesh, owners[ s ], problem ) )
            return false;
        vertexCount += parts[ s ].GetVertexCount();
    }
    if ( vertexCount != definition.GetRenderVertexCount() )
    {
        problem = "the cloth \"" + content.name + "\" maps " + CORE::UInt32ToString( definition.GetRenderVertexCount() ) + " render vertices, the submeshes it names of the mesh \"" +
                  CORE::CString( mesh->getName().c_str() ) + "\" have " + CORE::UInt32ToString( vertexCount );
        return false;
    }

    m_definition = definition;
    if ( !m_solver.Bind( m_definition, *skeleton, problem ) )
    {
        problem = "the cloth \"" + content.name + "\" cannot be bound to the skeleton: " + problem;
        return false;
    }
    if ( !m_renderable.Create( entity, subMeshes, problem ) )
        return false;

    m_handles.assign( skeleton->GetBoneCount(), -1 );
    Ogre::SkeletonInstance* instance = entity.getSkeleton();
    for ( UInt32 b=0; b<skeleton->GetBoneCount(); ++b )
    {
        const Ogre::String name = skeleton->GetBone( b ).name.STL_String();
        if ( instance->hasBone( name ) )
            m_handles[ b ] = (Int32) instance->getBone( name )->getHandle();
    }
    m_pose.Reserve( skeleton->GetBoneCount() );
    m_matrices.resize( instance->getNumBones() );
    m_subMeshes = parts;
    m_skinnedPositions.assign( (size_t) vertexCount * 3, 0.0f );
    m_skinnedNormals.assign( (size_t) vertexCount * 3, 0.0f );
    m_partPositions.clear();
    m_partNormals.clear();
    m_resolvedPositions.assign( (size_t) vertexCount * 3, 0.0f );
    m_resolvedNormals.assign( (size_t) vertexCount * 3, 0.0f );
    m_skeleton = skeleton;
    m_entity = &entity;
    m_isFirstUpdate = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreClothDeformer::Unbind( void )
{GUCEF_TRACE;

    m_renderable.Destroy();
    m_entity = GUCEF_NULL;
    m_skeleton = ANIMATION::TSkeletonDefinitionPtr();
    m_subMeshes.clear();
    m_handles.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreClothDeformer::IsBound( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

bool
COgreClothDeformer::Update( Float32 dt )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity || GUCEF_NULL == m_entity->getParentSceneNode() )
        return false;

    // the bones as the skeleton instance holds them now: the palette of GUCEF_Skinning and the model space pose of the solver
    m_entity->_updateSkeleton();
    Ogre::SkeletonInstance* instance = m_entity->getSkeleton();
    instance->_getBoneMatrices( &m_matrices[ 0 ] );
    for ( UInt32 b=0; b<m_handles.size(); ++b )
    {
        MATH::TFloat32Transform3D bone;
        if ( m_handles[ b ] >= 0 )
        {
            const Ogre::Bone* ogreBone = instance->getBone( (unsigned short) m_handles[ b ] );
            bone = ToMathTransform( ogreBone->_getDerivedPosition(), ogreBone->_getDerivedOrientation(), ogreBone->_getDerivedScale() );
        }
        m_pose.SetTransform( b, bone );
    }
    const Ogre::SceneNode* node = m_entity->getParentSceneNode();
    const MATH::TFloat32Transform3D world = ToMathTransform( node->_getDerivedPosition(), node->_getDerivedOrientation(), node->_getDerivedScale() );

    if ( m_isFirstUpdate )
    {
        m_solver.Reset( m_pose, world );
        m_isFirstUpdate = false;
    }
    else
        m_solver.Step( dt, m_pose, world );

    UInt32 first = 0;
    for ( size_t s=0; s<m_subMeshes.size(); ++s )
    {
        m_subMeshes[ s ].Skin( &m_matrices[ 0 ], (UInt32) m_matrices.size(), m_partPositions, m_partNormals );
        memcpy( &m_skinnedPositions[ (size_t) first * 3 ], &m_partPositions[ 0 ], m_partPositions.size() * sizeof( Float32 ) );
        memcpy( &m_skinnedNormals[ (size_t) first * 3 ], &m_partNormals[ 0 ], m_partNormals.size() * sizeof( Float32 ) );
        first += m_subMeshes[ s ].GetVertexCount();
    }
    // a mesh without normals gives the solver none: it uses its own
    bool hasNormals = true;
    for ( size_t s=0; s<m_subMeshes.size(); ++s )
        hasNormals = hasNormals && m_subMeshes[ s ].HasNormals();
    static const TFloat32Vector noNormals;
    if ( !m_solver.ResolveRender( m_skinnedPositions, hasNormals ? m_skinnedNormals : noNormals, m_resolvedPositions, m_resolvedNormals ) )
        return false;
    return m_renderable.Write( m_resolvedPositions, m_resolvedNormals );
}

/*-------------------------------------------------------------------------*/

void
COgreClothDeformer::SetWind( const MATH::TFloat32Vector3D& wind )
{GUCEF_TRACE;

    m_solver.SetWind( wind );
}

/*-------------------------------------------------------------------------*/

ANIMATION::CClothSolver&
COgreClothDeformer::GetSolver( void )
{GUCEF_TRACE;

    return m_solver;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CClothDefinition&
COgreClothDeformer::GetDefinition( void ) const
{GUCEF_TRACE;

    return m_definition;
}

/*-------------------------------------------------------------------------*/

COgreClothRenderable&
COgreClothDeformer::GetRenderable( void )
{GUCEF_TRACE;

    return m_renderable;
}

/*-------------------------------------------------------------------------*/

const COgreClothDeformer::TFloat32Vector&
COgreClothDeformer::GetSkinnedPositions( void ) const
{GUCEF_TRACE;

    return m_skinnedPositions;
}

/*-------------------------------------------------------------------------*/

const COgreClothDeformer::TFloat32Vector&
COgreClothDeformer::GetResolvedPositions( void ) const
{GUCEF_TRACE;

    return m_resolvedPositions;
}

/*-------------------------------------------------------------------------*/

const COgreClothDeformer::TFloat32Vector&
COgreClothDeformer::GetResolvedNormals( void ) const
{GUCEF_TRACE;

    return m_resolvedNormals;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
