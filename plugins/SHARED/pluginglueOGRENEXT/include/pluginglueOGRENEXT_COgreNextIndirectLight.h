/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINDIRECTLIGHT_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINDIRECTLIGHT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

#include "OgrePrerequisites.h"
#include "OgreColourValue.h"
#include "OgreHlmsPbsPrerequisites.h"
#include "OgreVector3.h"

namespace Ogre { class VctVoxelizer; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextHlmsPbs;

/**
 *  The light that the surfaces of a scene throw on each other, for scenes without baked light: the scene as a grid of voxels
 *  (Ogre::VctVoxelizer), the light of the lights in it with one more bounce (Ogre::VctLighting), and one of two ways to read it.
 *  - KIND_FIELD: a grid of probes (Ogre::IrradianceField) with the diffuse light, two textures for the materials. The shader is that of
 *    GucefIndirectLight_piece_all.any: the light outside the grid fades out over one cell and the scale of the voxels is applied.
 *  - KIND_VOXEL: the materials trace cones through the voxels, which gives reflections too and costs more.
 *
 *  The voxels have the Items with a material of the PBS that are visible, opaque, without a skeleton and in the render queues below 200, in a cube round
 *  them, or round the camera when they take more room than the range. Batches of COgreNextInstanceField and impostors are left out, and of a material
 *  graph the voxels have the values of the datablock. They are made again when the number of such Items changes, when the camera has moved a quarter of the
 *  cube and after Invalidate(); an Item that moves does not do it by itself. The number and the place are looked at once a second. The lights are followed: a change of one is drawn into the
 *  voxels, and the probes follow over a few frames. The first 16 lights count.
 *
 *  A feature of the pass: the materials have the light while SetActive( true ). Use from the thread that renders, Update() between two frames
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextIndirectLight : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 580;

    enum EKind
    {
        KIND_NONE = 0,
        KIND_VOXEL,
        KIND_FIELD
    };

    COgreNextIndirectLight( void );

    virtual ~COgreNextIndirectLight();

    /** Whether the render system has compute shaders and the jobs of the voxels and the probes are there (COgreNextHlmsSetup) */
    static bool IsSupported( void );

    /** The voxels along an edge of the cube, 32 to 256 and a multiple of 16, and the probes, 2 to 32 and a power of two; 128 and 16 at first. Before Create() */
    void SetResolution( UInt32 voxels, UInt32 probes );

    /** Half the edge of the largest cube, in units of the scene; 64 at first. Before Create() */
    void SetRange( Float32 range );

    bool Create( COgreNextHlmsPbs& hlms, Ogre::SceneManager& sceneManager, EKind kind, CORE::CString& problem );

    void Destroy( void );

    /** KIND_NONE without voxels */
    EKind GetKind( void ) const;

    /** A factor on the light. With KIND_VOXEL the mean of the three is used */
    void SetIntensity( const Float32 intensity[ 3 ] );

    /** The light from where the scene ends, KIND_VOXEL only: 1 shows a white surface as 1 */
    void SetAmbient( const Ogre::ColourValue& ambient );

    /** Makes the voxels again at the next Update(), for Items that moved or have other materials */
    void Invalidate( void );

    /** Draws what is out of date for a camera at 'eye'. False with the reason; the light is that of the last time then */
    bool Update( const Ogre::Vector3& eye, Float32 deltaSeconds, CORE::CString& problem );

    /** Whether the passes that are drawn next have the light */
    void SetActive( bool isActive );

    /** Whether there is light to draw with */
    bool IsReady( void ) const;

    UInt32 GetVoxelizeCount( void ) const;      /**< how often the voxels were made */
    UInt32 GetLightCount( void ) const;         /**< how often the lights were drawn into them */
    UInt32 GetItemCount( void ) const;          /**< the Items in the voxels */
    const Ogre::Vector3& GetOrigin( void ) const;   /**< the lowest corner of the cube */
    Float32 GetSize( void ) const;              /**< the edge of the cube */

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< Ogre::Item* > TItemVector;

    bool HasField( bool casterPass ) const;

    /** The Items for the voxels, their box and the brightest light that their materials give */
    void CollectItems( TItemVector& items, Ogre::Vector3& lowest, Ogre::Vector3& highest );

    /** The number of Items that CollectItems() would find, but for those without a box */
    size_t CountItems( void ) const;

    /** The cube for a box and a camera */
    void PlaceCube( const Ogre::Vector3& lowest, const Ogre::Vector3& highest, const Ogre::Vector3& eye );

    void Voxelize( const Ogre::Vector3& eye );

    /** What the light in the voxels depends on, and the brightest light on a surface */
    void ReadLights( TFloatVector& values, Float32& brightest ) const;

    COgreNextIndirectLight( const COgreNextIndirectLight& src );              /**< not implemented */
    COgreNextIndirectLight& operator=( const COgreNextIndirectLight& src );   /**< not implemented */

    private:

    EKind m_kind;
    UInt32 m_voxelResolution;
    UInt32 m_probeResolution;
    Float32 m_range;
    COgreNextHlmsPbs* m_hlms;
    Ogre::SceneManager* m_sceneManager;
    Ogre::VctVoxelizer* m_voxelizer;
    Ogre::VctLighting* m_lighting;
    Ogre::IrradianceField* m_field;
    Float32 m_intensity[ 3 ];
    Ogre::ColourValue m_ambient;
    bool m_isInvalid;
    bool m_isReady;
    bool m_isCubeAtCamera;          /**< the scene is larger than the range */
    Ogre::Vector3 m_origin;
    Float32 m_size;
    Ogre::Vector3 m_eye;            /**< of the camera when the cube was placed */
    size_t m_sceneItemCount;        /**< the Items for voxels of the whole scene when they were made */
    UInt32 m_itemCount;
    Float32 m_secondsSinceCheck;    /**< of the Items and the place of the camera */
    Float32 m_brightestEmission;
    TFloatVector m_lightValues;     /**< of the light that is in the voxels */
    TFloatVector m_newLightValues;
    UInt32 m_openProbes;            /**< those that wait for the light in the voxels */
    UInt32 m_voxelizeCount;
    UInt32 m_lightCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINDIRECTLIGHT_H ? */
