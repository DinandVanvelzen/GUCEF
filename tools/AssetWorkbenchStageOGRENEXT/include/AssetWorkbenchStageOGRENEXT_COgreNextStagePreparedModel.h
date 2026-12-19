/*
 *  AssetWorkbenchStageOGRENEXT: the prepared model of the cook target "ogrenext"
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEPREPAREDMODEL_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEPREPAREDMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#include "AssetWorkbenchLib_CIStagePreparedModel.h"
#define ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#include "AssetWorkbenchLib_CAssetLoadControl.h"
#define ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADCONTROL_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the pool-thread step of loading a model makes on OgreNext for COgreNextStageModel::Load() on the render thread: the mesh
 *  file read into memory through the resource system (the "prepared" state of OgreNext), a v2 mesh or a v1 mesh that Load() imports.
 *  Nothing here is on the GPU. Made by Prepare() (COgreNextStageBackend::PrepareModel()) and given back to the backend with
 *  DiscardPrepared() whether or not it was loaded: loading takes what it holds, and discarding what is left of it releases that.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStagePreparedModel : public ASSETWORKBENCH::CIStagePreparedModel
{
    public:

    COgreNextStagePreparedModel( void );

    virtual ~COgreNextStagePreparedModel() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsValid( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetProblem( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Reads the file of the mesh into memory: a v2 mesh as the prepared state of the mesh manager, a v1 mesh as the prepared state of
     *  the v1 mesh manager. The control may be NULL. NULL when it was cancelled before anything was prepared; an object that is not
     *  valid, with the reason, when it failed or was cancelled later. Any thread
     */
    static COgreNextStagePreparedModel* Prepare( const CORE::CString& group, const CORE::CString& name, const ASSETWORKBENCH::CAssetLoadControl* control );

    /**
     *  Reads the head of a mesh file of a resource group and tells whether it is a v1 mesh (the formats of Ogre 1.x and the legacy
     *  format that OgreNext writes for v1 meshes) or a v2 mesh. False with the reason when the file is not found or no mesh file
     */
    static bool IsV1MeshFile( const CORE::CString& group, const CORE::CString& name, bool& isV1, CORE::CString& problem );

    /** Whether the mesh is a v1 mesh that Load() imports into a v2 mesh */
    bool IsV1( void ) const;

    /** The prepared v2 mesh; empty for a v1 mesh, when the mesh was in the resource system already, or after Take() */
    const Ogre::MeshPtr& GetMesh( void ) const;

    /** The prepared v1 mesh; empty for a v2 mesh, or after Take() */
    const Ogre::v1::MeshPtr& GetMeshV1( void ) const;

    /** Hands out what is held: the loader of the mesh uses it up. The object stays valid and empty */
    void Take( Ogre::MeshPtr& mesh, Ogre::v1::MeshPtr& meshV1 );

    /** Lets go of what is held and was not taken: a prepared mesh that was not loaded leaves its manager. Render thread */
    void Release( void );

    private:

    COgreNextStagePreparedModel( const COgreNextStagePreparedModel& src );
    COgreNextStagePreparedModel& operator=( const COgreNextStagePreparedModel& src );

    private:

    Ogre::MeshPtr m_mesh;
    Ogre::v1::MeshPtr m_meshV1;
    bool m_isV1;
    bool m_valid;
    CORE::CString m_problem;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEPREPAREDMODEL_H ? */
