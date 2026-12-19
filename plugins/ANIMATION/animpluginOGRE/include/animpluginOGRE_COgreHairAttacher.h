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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H
#include "gucefANIMATION_CHairStrandsDefinition.h"
#define GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H
#endif /* GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#include "animpluginOGRE_macros.h"
#define GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_MACROS_H ? */

#include "OgreMatrix4.h"

namespace Ogre { class Entity; class Camera; }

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
 *  Attaches the groom of a CHairStrandsDefinition (the document that CHairCook writes as "<name>.guphair.<codec>" and names with the node
 *  property "gucefHair") to an Ogre entity, selects the strands and points of a level of detail and keeps them on the skin. This class makes
 *  the strand point data; COgreHairRenderer draws it (ribbons made from the points and widths, a material per group, shadows, the baked
 *  texture).
 *
 *  The points of the definition are in the space of the mesh in its bind pose. Update() moves every selected strand rigidly with the skin at
 *  its root: the matrix of the strand is the weighted sum of the matrices of its skin joints (CHairStrandsDefinition::SGroup::bindJoints and
 *  bindWeights, the bone matrices that GUCEF_Skinning uses: derived transform of the bone times the inverse of its bind pose), applied to
 *  all points of the strand. A group that is not bound follows the bone of the node name of the definition when the skeleton has one, and
 *  stays at the identity otherwise. The result is in the space of the entity.
 *
 *  The levels of detail are those of the definition (SelectLod(), the strands and points that the uniform rule of the header of
 *  CHairStrandsDefinition keeps; level 0 when the definition has none: all drawn strands and all points). A level that is not visible gives no
 *  strands. ChooseLod() picks the level for a projected size; UpdateLod() measures that size for a camera.
 *
 *  What a renderer reads, per group (GetGroup()): the points of the kept strands, 3 floats each, in the space of the entity (the strands one
 *  after the other, root to tip, strand k owns strandPointCount[ k ] points from strandFirstPoint[ k ]), the width of every point (the width of the
 *  point, or of the group, scaled linearly from rootScale at the root to tipScale at the tip by the position of the point in the strand it was
 *  kept from and by the thickness scale of the level), the colour of every point when the group has them, the root texture coordinates of
 *  every kept strand and the material name. GetRevision() changes with every Update() and SelectLod(). Guide strands are not drawn and are not
 *  in the data. COgreHairRenderer keeps the vertex data of the strands in buffers that it writes when GetRevision() changed.
 *
 *  Not thread safe: use it from the thread that renders. The entity must outlive the attacher.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreHairAttacher
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** The strands of one group at the selected level, in the space of the entity */
    struct GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP SGroupStrands
    {
        CORE::CString name;
        CORE::CString material;
        TFloat32Vector points;                  /**< 3 per point */
        TFloat32Vector widths;                  /**< 1 per point */
        TFloat32Vector colours;                 /**< 3 per point, or none */
        TUInt32Vector strandFirstPoint;         /**< per kept strand, into the lists above */
        TUInt32Vector strandPointCount;
        TUInt32Vector sourceStrand;             /**< per kept strand the strand of the group it was kept from */
        TFloat32Vector rootUVs;                 /**< 2 per kept strand, or none */
    };

    COgreHairAttacher( void );

    ~COgreHairAttacher();

    /**
     *  Binds a copy of 'definition' to 'entity' and selects level 0, which places the strands on the bind pose. False, with the reason in
     *  'problem', for an invalid definition, a bound groom on an entity without skeleton, a joint the skeleton lacks, or a bind mesh that is
     *  not the mesh of the entity. Allocates
     */
    bool Bind( Ogre::Entity& entity, const ANIMATION::CHairStrandsDefinition& definition, CORE::CString& problem );

    void Unbind( void );

    bool IsBound( void ) const;

    const ANIMATION::CHairStrandsDefinition& GetDefinition( void ) const;

    /** The levels that can be selected: those of the definition, 1 when it has none */
    UInt32 GetLodCount( void ) const;

    /** Selects the level and rebuilds the point lists (allocates); false for a level the definition does not have */
    bool SelectLod( UInt32 lod );

    UInt32 GetSelectedLod( void ) const;

    /**
     *  The level for a projected size, the fraction of the screen height that the entity covers: a level applies from its screenSize down to
     *  the screenSize of the next one, so the last level whose screenSize is at least the projected size, level 0 above them all
     */
    static UInt32 ChooseLod( const ANIMATION::CHairStrandsDefinition& definition, Float32 projectedSize );

    /** The fraction of the screen height that the bounding sphere of the entity covers for the camera */
    static Float32 GetProjectedSize( const Ogre::Entity& entity, const Ogre::Camera& camera );

    /** Selects the level for the camera (ChooseLod() of GetProjectedSize()) */
    bool UpdateLod( const Ogre::Camera& camera );

    /** Takes the bones of the skeleton instance of the entity as they are (so it runs after the pose is applied) and moves the strands. Allocates nothing for an unchanged level */
    bool Update( void );

    UInt32 GetGroupCount( void ) const;

    const SGroupStrands& GetGroup( UInt32 index ) const;

    /** The kept strands and points of all groups */
    UInt32 GetStrandCount( void ) const;
    UInt32 GetPointCount( void ) const;

    UInt32 GetRevision( void ) const;

    private:

    COgreHairAttacher( const COgreHairAttacher& src );              /**< not implemented */
    COgreHairAttacher& operator=( const COgreHairAttacher& src );   /**< not implemented */

    /** What a group needs to be moved: its kept points as indices of its point list and the strand matrix per kept strand */
    class SGroupState
    {
        public:

        TUInt32Vector sourcePoints;
        GUCEF::vector< UInt32 > strandOfPoint;      /**< per kept point the index of its kept strand */
        GUCEF::vector< Float32 > matrices;          /**< 12 per kept strand: the 3x4 matrix */
    };

    typedef GUCEF::vector< SGroupStrands > TGroupVector;
    typedef GUCEF::vector< SGroupState > TStateVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    private:

    Ogre::Entity* m_entity;
    ANIMATION::CHairStrandsDefinition m_definition;
    TInt32Vector m_handles;                     /**< per joint of the definition the bone handle */
    Int32 m_nodeBone;                           /**< the bone of the node name of the definition, -1 for none */
    TGroupVector m_groups;
    TStateVector m_states;
    GUCEF::vector< Ogre::Affine3 > m_matrices;
    UInt32 m_lod;
    UInt32 m_revision;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H ? */
