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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESH_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreMesh2.h>
#include <OgreVector3.h>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTUPLOAD_H
#include "pluginglueOGRENEXT_CIOgreNextUpload.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTUPLOAD_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTUPLOAD_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H
#include "pluginglueOGRENEXT_COgreNextDynamicMeshData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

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

/**
 *  An object of a scene whose mesh is replaced while it is drawn, such as a piece of a surface that changes:
 *
 *      mesh.Create( sceneManager, "surface", position, true );
 *      mesh.SetDatablock( 0, datablock );
 *      mesh.Build( data );                     // takes the arrays, sends nothing yet
 *      mesh.Upload( maxBytes );                // once per frame until IsReady(), or COgreNextUploadQueue does it
 *      mesh.Swap();                            // the new mesh is drawn from the next frame on, the old one goes
 *
 *  The new mesh is made beside the one that is drawn and stays hidden until Swap(), which sends nothing. Several objects whose Swap() is called
 *  between the same two frames change in one frame.
 *
 *  The buffers are written once and never again. The memory of an old mesh is free again when the render system has drawn the frames that use it.
 *
 *  All of it belongs on the thread that draws, inside of a COgreNextRenderContextScope. Destroy(), or the destructor, comes before the scene
 *  manager goes.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextDynamicMesh : public CIOgreNextUpload
{
    public:

    COgreNextDynamicMesh( void );

    virtual ~COgreNextDynamicMesh();

    /** Makes the node of the object. A static object is for one that does not move: SetPosition() then costs an update of all static objects */
    void Create( Ogre::SceneManager& sceneManager, const CORE::CString& name, const Ogre::Vector3& position, bool isStatic );

    void Destroy( void );

    bool IsCreated( void ) const;

    void SetPosition( const Ogre::Vector3& position );

    /** The material of a part of the data, for the mesh that is drawn and those after it. NULL gives the default material */
    void SetDatablock( UInt32 part, Ogre::HlmsDatablock* datablock );

    void SetCastShadows( bool castShadows );

    void SetRenderQueueGroup( UInt8 group );

    void SetVisibilityFlags( UInt32 flags );

    /** The record of the object in COgreNextHlmsPbs::GetObjectData(), 0 for none */
    void SetObjectData( UInt32 index );

    /** The shares of the picture below which the levels 1, 2, ... are drawn, for the meshes that are built afterwards. The share is that of the sphere around
     *  the mesh, as the level strategy of COgreNextRootSetup has it, see GetScreenShare(). A level without a share is not drawn */
    void SetLevelScreenShares( const Float32* shares, UInt32 count );

    /** The share of the picture that a sphere has at a distance from the camera, so that levels can begin at a distance */
    static Float32 GetScreenShare( const Ogre::Camera& camera, Float32 radius, Float32 distance );

    /** Shadow maps take the level that is so many levels coarser than the one in the picture, 0 at first. For the meshes that are built afterwards */
    void SetShadowLevelOffset( UInt32 levels );

    void SetVisible( bool isVisible );

    /** Starts a new mesh from 'data', whose content is exchanged with that of the last build, so its memory can be filled again. A mesh
     *  that waits for Swap() is dropped. False when the data is not valid; then nothing changes */
    bool Build( COgreNextDynamicMeshData& data );

    /** The bytes of the new mesh that are not sent yet */
    virtual UInt64 GetPendingSize( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt64 UploadPieces( UInt64 maxBytes, bool atLeastOne ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the new mesh is complete and Swap() can show it */
    bool IsReady( void ) const;

    /** Shows the new mesh in place of the old one. False when there is none that is ready */
    bool Swap( void );

    /** Drops the new mesh */
    void Discard( void );

    /** The tag of the data of the mesh that is drawn, 0 without one */
    UInt64 GetTag( void ) const;

    /** The tag of the data of the new mesh, 0 without one */
    UInt64 GetPendingTag( void ) const;

    /** The bytes of the buffers of the mesh that is drawn */
    UInt64 GetSize( void ) const;

    /** The object that is drawn, NULL without one or when its mesh is empty. Valid until the next Swap() */
    Ogre::Item* GetItem( void ) const;

    Ogre::SceneNode* GetNode( void ) const;

    private:

    /** A buffer of the new mesh, in the order in which they are sent */
    class CStep
    {
        public:

        enum EKind
        {
            KIND_VERTICES = 0,
            KIND_INDICES
        };

        CStep( void );

        EKind kind;
        UInt32 part;
        UInt32 level;
        UInt32 bytesPerElement;
        size_t elementCount;
        size_t sentCount;
        Ogre::BufferPacked* buffer;
    };

    /** A mesh with the object that draws it */
    class CState
    {
        public:

        CState( void );

        Ogre::MeshPtr mesh;
        Ogre::Item* item;
        GUCEF::vector< UInt32 > parts;      /**< the part of the data for each sub mesh */
        UInt64 tag;
        UInt64 size;
    };

    typedef GUCEF::vector< CStep >                      TStepVector;
    typedef GUCEF::vector< Ogre::HlmsDatablock* >       TDatablockVector;
    typedef GUCEF::vector< Float32 >                    TFloatVector;
    typedef GUCEF::vector< UInt16 >                     TShortIndexVector;
    typedef GUCEF::vector< UInt8 >                      TByteVector;

    void AddStep( CStep::EKind kind, UInt32 part, UInt32 level, UInt32 bytesPerElement, size_t elementCount );
    void MakeBuffer( CStep& step );
    void SendElements( CStep& step, size_t count );
    void Finish( void );
    void ApplySettings( CState& state ) const;
    void DestroyState( CState& state );
    void ReleaseSteps( void );

    COgreNextDynamicMesh( const COgreNextDynamicMesh& src );              /**< not implemented */
    COgreNextDynamicMesh& operator=( const COgreNextDynamicMesh& src );   /**< not implemented */

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::VaoManager* m_vaoManager;
    Ogre::SceneNode* m_node;
    CORE::CString m_name;
    bool m_isStatic;
    bool m_isVisible;
    bool m_castShadows;
    Int32 m_renderQueueGroup;       /**< -1 for the default */
    UInt32 m_visibilityFlags;
    bool m_hasVisibilityFlags;
    UInt32 m_objectData;
    UInt32 m_shadowLevelOffset;
    TFloatVector m_levelShares;
    TDatablockVector m_datablocks;
    COgreNextDynamicMeshData m_data;        /**< of the new mesh, until it is sent */
    TShortIndexVector m_shortIndices;
    TByteVector m_verticesWithOffsets;      /**< a piece of the vertices, each with its offset behind it */
    TStepVector m_steps;
    size_t m_step;
    UInt64 m_pendingSize;
    bool m_isBuilding;
    bool m_isReady;
    CState m_shown;
    CState m_next;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESH_H ? */
