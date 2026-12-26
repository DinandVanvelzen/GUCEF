/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#include "pluginglueOGRENEXT_COgreNextObjectData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIPBAKER_H
#include "animpluginOGRENEXT_CCrowdClipBaker.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIPBAKER_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIPBAKER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDMATERIAL_H
#include "animpluginOGRENEXT_COgreNextCrowdMaterial.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDMATERIAL_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDMATERIAL_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDMESH_H
#include "animpluginOGRENEXT_COgreNextCrowdMesh.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDMESH_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDMESH_H ? */

#include "OgreRay.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Thousands of animated characters. The clips are baked into skinning matrices (CCrowdClipBaker) that lie in the parameter buffer of the PBS of GUCEF, and the
 *  vertex shader poses the vertices from them. A character is an item without a skeleton: OgreNext culls it, gives it its level of detail and draws those with the same
 *  level and material as one instanced draw. The pose of a character does not depend on its distance, so nothing jumps where a level of detail changes but the geometry
 *  itself.
 *
 *  Mesh sets are the kinds of characters: their meshes with the levels of detail, their materials and their clips. Characters are made of a mesh set; one that is
 *  removed is kept for the next of its set, so making a character allocates nothing when one was removed before or Reserve() has made it.
 *
 *  A change of clips blends the poses over a time. A change during a blend waits until it is over; of several the last one counts. A looped clip that follows a looped one
 *  goes on at the same part of the cycle, and one that starts otherwise starts at another part for each character, so that they do not walk in step.
 *
 *  Per frame: SetTransform() and Play() for what changed, then Update(), then render the frame. None of these allocates; OgreNext does when a character starts or stops to dissolve. All of it belongs to the thread that renders. Clear(), or
 *  destroy it, before the scene manager goes. It needs COgreNextHlmsPbs.
 */
class GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP COgreNextCrowd
{
    public:

    typedef COgreNextCrowdMesh::TLevelVector            TLevelVector;
    typedef GUCEF::vector< Ogre::HlmsPbsDatablock* >    TDatablockVector;

    /** The value of a mesh set or a character that is none */
    static const UInt32 None = 0;

    explicit COgreNextCrowd( Ogre::SceneManager& sceneManager );

    ~COgreNextCrowd();

    /**
     *  Adds a kind of characters. 'levels' are its meshes (COgreNextCrowdMesh::Create), 'datablocks' the materials of the sub meshes with NULL or nothing for that of the mesh, of
     *  which copies are made: later changes of a datablock are not seen. The meshes may go after that. Allocates and reads geometry back: not while a frame is drawn.
     *  @return the mesh set, None with the reason
     */
    UInt32 AddMeshSet( const CORE::CString& name, const TLevelVector& levels, const TDatablockVector& datablocks, const CCrowdClipBaker& clips, CORE::CString& problem );

    /** Makes characters for later, so that AddCharacter() allocates nothing for the first 'count' */
    bool Reserve( UInt32 meshSet, UInt32 count );

    /** The clips of a mesh set, NULL when there is none */
    const CCrowdClipBaker* GetClips( UInt32 meshSet ) const;

    /** The mesh that is drawn */
    Ogre::MeshPtr GetMesh( UInt32 meshSet ) const;

    /** Adds a character that shows the first clip, at the origin, without tint, glow, outline or dissolving. None when there is no such mesh set */
    UInt32 AddCharacter( UInt32 meshSet );

    void RemoveCharacter( UInt32 character );

    /** Removes all characters and mesh sets */
    void Clear( void );

    bool IsCharacter( UInt32 character ) const;

    UInt32 GetCharacterCount( void ) const;

    void SetTransform( UInt32 character, const Ogre::Vector3& position, const Ogre::Quaternion& orientation, Float32 scale = 1.0f );

    /**
     *  Plays a clip of the mesh set (CCrowdClipBaker::FindClip) at 'speed' times its speed, blended in over 'blendTime' seconds. For a looped clip that plays already only the speed
     *  changes. False without such a character or clip
     */
    bool Play( UInt32 character, UInt32 clip, Float32 speed = 1.0f, Float32 blendTime = 0.2f );

    /** The clip that plays or is blended in */
    UInt32 GetClip( UInt32 character ) const;

    /** The time in that clip in seconds */
    Float32 GetClipTime( UInt32 character ) const;

    void SetClipTime( UInt32 character, Float32 time );

    /** Whether a clip that is not looped is at its end */
    bool IsClipFinished( UInt32 character ) const;

    /** Whether a change of clips goes on */
    bool IsBlending( UInt32 character ) const;

    void SetVisible( UInt32 character, bool isVisible );

    /** The values of COgreNextCrowdMaterial. A width of 0 takes the outline away; the first outline of a character makes an item for it */
    void SetTint( UInt32 character, const Ogre::ColourValue& colour, Float32 strength );
    void SetGlow( UInt32 character, const Ogre::ColourValue& colour, Float32 strength );
    void SetDissolve( UInt32 character, Float32 dissolve );
    void SetOutline( UInt32 character, const Ogre::ColourValue& colour, Float32 width );

    /** A value for the materials of the application, 0 to 2: the user values from 13 on */
    void SetUserValue( UInt32 character, UInt32 index, Float32 value );

    /** Advances the clips and sends the values of the characters to the object data of the PBS */
    void Update( Float32 seconds );

    /** The transform of a bone in the pose that is shown, near or far, in the space of the character */
    bool GetBoneTransform( UInt32 character, UInt32 bone, MATH::TFloat32Transform3D& transform ) const;

    /** The character whose posed bones a ray of the world hits first, None when it hits none. Those that are not visible are left out. 'distance' is in lengths of the direction of the ray */
    UInt32 Pick( const Ogre::Ray& ray, Float32& distance ) const;

    /** For what the crowd does not have a function for. The nodes and the items belong to the crowd; NULL when there is no such character */
    Ogre::SceneNode* GetSceneNode( UInt32 character ) const;
    Ogre::Item* GetItem( UInt32 character ) const;

    /** The mesh set of a character, None without one */
    UInt32 GetMeshSet( UInt32 character ) const;

    private:

    /** A clip that plays */
    class CPlay
    {
        public:

        CPlay( void );

        UInt32 clip;
        Float32 speed;
        Float32 time;
    };

    class CMeshSet;

    /** A character or one that waits for its next use */
    class CCharacter
    {
        public:

        CCharacter( void );

        UInt32 meshSet;             /**< the index in m_meshSets */
        UInt32 generation;
        bool isUsed;
        bool isVisible;
        bool isDissolving;
        bool isWaiting;             /**< 'next' starts when the blend is over */
        Ogre::SceneNode* node;
        Ogre::Item* item;
        Ogre::Item* outline;        /**< NULL until there was one */
        UInt32 record;              /**< of the object data */
        CPlay now;
        CPlay before;
        CPlay next;
        Float32 blendTime;          /**< of the blend that goes on, 0 for none */
        Float32 blendPast;
        Float32 nextBlendTime;
        COgreNextCrowdMaterial::TObjectData data;
    };

    typedef GUCEF::vector< CCharacter >     TCharacterVector;
    typedef GUCEF::vector< CMeshSet* >      TMeshSetVector;

    /** Bits of the number of a character for its place, the others count its uses */
    static const UInt32 PlaceBits = 20;

    CCharacter* Find( UInt32 character );
    const CCharacter* Find( UInt32 character ) const;

    void DestroyMeshSet( CMeshSet& set );
    bool MakeCharacter( UInt32 meshSetIndex );
    Ogre::Item* MakeItem( CCharacter& character, COgreNextCrowdMaterial::ELook look );
    void SetLook( CCharacter& character, COgreNextCrowdMaterial::ELook look );
    void ShowItems( CCharacter& character );
    void StartClip( CCharacter& character, UInt32 place, const CPlay& play, Float32 blendTime );
    void WritePose( CCharacter& character );

    /** The mixed rows of the skinning matrix of a bone, as the shader has them */
    void GetPosedMatrix( const CCharacter& character, UInt32 bone, Float32* rows ) const;

    COgreNextCrowd( const COgreNextCrowd& src );              /**< not implemented */
    COgreNextCrowd& operator=( const COgreNextCrowd& src );   /**< not implemented */

    private:

    Ogre::SceneManager& m_sceneManager;
    COgreNextCrowdMaterial::THlms* m_hlms;
    TMeshSetVector m_meshSets;
    TCharacterVector m_characters;
    UInt32 m_characterCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H ? */
