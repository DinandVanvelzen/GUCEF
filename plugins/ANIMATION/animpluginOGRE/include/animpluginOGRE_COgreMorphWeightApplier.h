/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H
#define GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#include "animpluginOGRE_macros.h"
#define GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_MACROS_H ? */

#include "OgrePrerequisites.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre { class VertexPoseKeyFrame; class Entity; class Mesh; class AnimationState; }

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Drives the poses of an entity (Ogre 1.x manual pose animation). Runs on the thread that owns Ogre only.
 *
 *  Attach() creates on the mesh the animation ManualAnimationName (length 1) with a pose track per vertex data
 *  that has poses and one key frame at time 0 that references every pose of that vertex data; Apply() writes the
 *  weights into the influences of that key frame. The poses of a mesh that share a name (one per submesh) are one
 *  weight. The animation is shared by all appliers of one mesh: it is removed when the last one detaches.
 *  An entity that was made before the mesh had any vertex animation is initialised again by Attach().
 *
 *  Apply() allocates nothing.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreMorphWeightApplier
{
    public:

    /** "gucef/morphWeights" */
    static const char* const ManualAnimationName;

    COgreMorphWeightApplier( void );

    /** Detach() */
    ~COgreMorphWeightApplier();

    /** False when the mesh has no poses. Creates the manual animation on the mesh when absent (once per mesh),
     *  refreshes the animation states of the entity and enables the state of the manual animation. Allocates */
    bool Attach( Ogre::Entity* entity );

    /** Disables the state; removes the manual animation when no other applier uses it */
    void Detach( void );

    bool IsAttached( void ) const;

    /** The number of distinct pose names, in the order of the first pose index of each */
    UInt32 GetWeightCount( void ) const;

    const CORE::CString& GetWeightName( UInt32 index ) const;

    /** Exact name first, then the part after the last '/' or '.' of the given name */
    Int32 FindWeight( const CORE::CString& name ) const;

    /** Sets the weight of every pose of that name (one per submesh) */
    bool SetWeight( UInt32 index, Float32 weight );

    Float32 GetWeight( UInt32 index ) const;

    /** Sets the weights to the ones the pose animation 'clipName' of the mesh has at 'time'
     *  (VertexAnimationTrack::getInterpolatedKeyFrame); weights the clip does not reference become 0.
     *  False when the mesh has no such pose animation */
    bool SampleMeshAnimation( const CORE::CString& clipName, Float32 time );

    /** updatePoseReference for every pose, then _notifyDirty */
    void Apply( void );

    private:

    COgreMorphWeightApplier( const COgreMorphWeightApplier& src );               /**< not implemented */
    COgreMorphWeightApplier& operator=( const COgreMorphWeightApplier& src );    /**< not implemented */

    private:

    struct SPoseSlot
    {
        Ogre::VertexPoseKeyFrame* keyFrame;
        UInt16 poseIndex;
        UInt32 weight;                      /**< index of the weight that drives this pose */
    };
    typedef GUCEF::vector< SPoseSlot > TPoseSlotVector;
    typedef GUCEF::vector< CORE::CString > TStringVector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;

    Ogre::Entity* m_entity;
    Ogre::Mesh* m_mesh;
    Ogre::AnimationState* m_state;
    TPoseSlotVector m_slots;                /**< per pose of the mesh, by pose index */
    TStringVector m_names;
    TFloat32Vector m_weights;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H ? */
