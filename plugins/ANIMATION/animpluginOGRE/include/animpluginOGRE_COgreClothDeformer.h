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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHDEFORMER_H
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHDEFORMER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CCLOTHDEFINITION_H
#include "gucefANIMATION_CClothDefinition.h"
#define GUCEF_ANIMATION_CCLOTHDEFINITION_H
#endif /* GUCEF_ANIMATION_CCLOTHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CCLOTHSOLVER_H
#include "gucefANIMATION_CClothSolver.h"
#define GUCEF_ANIMATION_CCLOTHSOLVER_H
#endif /* GUCEF_ANIMATION_CCLOTHSOLVER_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKINNEDSUBMESH_H
#include "animpluginOGRE_COgreSkinnedSubMesh.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKINNEDSUBMESH_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKINNEDSUBMESH_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHRENDERABLE_H
#include "animpluginOGRE_COgreClothRenderable.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHRENDERABLE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHRENDERABLE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Puts a cloth on screen: the cloth of a CClothDefinition (the document that CClothCook writes as "<name>.gupcloth.<codec>" and names with the
 *  node property "gucefCloth") on the Ogre entity that shows its render mesh.
 *
 *  Bind() reads the submeshes the cloth covers (COgreSkinnedSubMesh, the render vertices are those of the submeshes of
 *  CClothDefinition::SContent::renderSubMeshes in order, all submeshes of the mesh when it is empty), binds a CClothSolver to the skeleton
 *  definition, and makes the geometry that is drawn instead (COgreClothRenderable: a clone of the submeshes, the original SubEntities hidden).
 *
 *  Update() takes the bones of the skeleton instance of the entity as they are (so it runs after the pose is applied): the model space pose of the
 *  bones of the skeleton definition goes to the solver together with the world transform of the scene node of the entity, so the colliders of
 *  the definition follow their bones; the solver steps by 'dt' (the first update puts the garment on the skin instead); the render mesh is skinned
 *  on the CPU with the same bone matrices as GUCEF_Skinning uses; CClothSolver::ResolveRender() gives the render vertices, which are written
 *  to the clone. Vertices that the solver does not move keep their skinned place.
 *
 *  Not thread safe: use it from the thread that renders. The entity must outlive the deformer; Unbind() or the destructor show the original
 *  SubEntities again. A mesh with a layout other than that of GUCEF_Skinning is drawn as it is by the clone, which has no skeleton: a material
 *  that skins with Ogre hardware skinning is refused by the renderer of Ogre, not by name here.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreClothDeformer
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;

    COgreClothDeformer( void );

    ~COgreClothDeformer();

    /**
     *  Binds a copy of 'definition' to 'entity' (which has a skeleton and a scene node) whose skeleton is that of 'skeleton'. False, with the
     *  reason in 'problem', for an invalid definition, a render mesh that is not the mesh of the entity, a submesh the cloth names that the
     *  mesh lacks, a render vertex count that differs from that of the submeshes, a bone or collider bone the skeleton lacks, or geometry that
     *  cannot be made. Allocates
     */
    bool Bind( Ogre::Entity& entity, const ANIMATION::CClothDefinition& definition, const ANIMATION::TSkeletonDefinitionPtr& skeleton, CORE::CString& problem );

    /** Shows the original SubEntities and removes the clone */
    void Unbind( void );

    bool IsBound( void ) const;

    /** Steps the cloth by 'dt' seconds and writes the result; false when unbound. The first call places the garment on the skin and steps nothing */
    bool Update( Float32 dt );

    /** The velocity of the air in world space (default none) */
    void SetWind( const MATH::TFloat32Vector3D& wind );

    ANIMATION::CClothSolver& GetSolver( void );

    const ANIMATION::CClothDefinition& GetDefinition( void ) const;

    COgreClothRenderable& GetRenderable( void );

    /** The vertices of the last Update(): the skinned render mesh and what the solver resolved, model space, 3 floats per vertex */
    const TFloat32Vector& GetSkinnedPositions( void ) const;
    const TFloat32Vector& GetResolvedPositions( void ) const;
    const TFloat32Vector& GetResolvedNormals( void ) const;

    private:

    COgreClothDeformer( const COgreClothDeformer& src );              /**< not implemented */
    COgreClothDeformer& operator=( const COgreClothDeformer& src );   /**< not implemented */

    typedef GUCEF::vector< COgreSkinnedSubMesh > TSubMeshVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    private:

    Ogre::Entity* m_entity;
    ANIMATION::CClothDefinition m_definition;
    ANIMATION::TSkeletonDefinitionPtr m_skeleton;
    ANIMATION::CClothSolver m_solver;
    COgreClothRenderable m_renderable;
    TSubMeshVector m_subMeshes;
    TInt32Vector m_handles;                     /**< per bone of the skeleton definition the bone handle of the skeleton of the entity, -1 for none */
    ANIMATION::CModelSpacePose m_pose;
    GUCEF::vector< Ogre::Affine3 > m_matrices;
    TFloat32Vector m_skinnedPositions;
    TFloat32Vector m_skinnedNormals;
    TFloat32Vector m_partPositions;
    TFloat32Vector m_partNormals;
    TFloat32Vector m_resolvedPositions;
    TFloat32Vector m_resolvedNormals;
    bool m_isFirstUpdate;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHDEFORMER_H ? */
