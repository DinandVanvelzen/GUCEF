/*
 *  AssetWorkbenchStageOGRE: the pool-thread part of loading a model on the Ogre 1.x stage backend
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPREPAREDMODEL_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPREPAREDMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreMesh.h>
#include <OgreAny.h>

#ifndef ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#include "AssetWorkbenchLib_CIStagePreparedModel.h"
#define ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#include "AssetWorkbenchLib_CAssetLoadControl.h"
#define ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADCONTROL_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the pool-thread step of loading a model makes on Ogre 1.x for COgreStageModel::Load() on the render thread: the import of a
 *  source model (the part of the Assimp codec that takes the time, kept as an opaque value) and the Ogre mesh in its prepared state
 *  (the file read into memory). Nothing here is on the GPU. Made by Prepare() (COgreStageBackend::PrepareModel()) and given back
 *  to the backend with DiscardPrepared() whether or not it was loaded: loading takes what it holds, and discarding what is left
 *  of it releases that.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStagePreparedModel : public ASSETWORKBENCH::CIStagePreparedModel
{
    public:

    COgreStagePreparedModel( void );

    virtual ~COgreStagePreparedModel() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsValid( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetProblem( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Reads the file and, for a source model, imports it with the Assimp codec of Ogre (the codec has a prepare mode); the mesh is
     *  prepared in the resource system of Ogre when it is not there yet. The control may be NULL. NULL when it was cancelled before
     *  anything was prepared; an object that is not valid, with the reason, when it failed or was cancelled later. Any thread
     */
    static COgreStagePreparedModel* Prepare( const CORE::CString& group, const CORE::CString& name, const ASSETWORKBENCH::CAssetLoadControl* control );

    /** The prepared mesh; empty when the mesh was in the resource system already, or after Take() */
    const Ogre::MeshPtr& GetMesh( void ) const;

    /** Whether the import of a source model was kept */
    bool HasImport( void ) const;

    /** The import of a source model; empty without one */
    const Ogre::Any& GetImport( void ) const;

    /** Hands out what is held: the loader of the mesh uses it up. The object stays valid and empty */
    void Take( Ogre::MeshPtr& mesh, Ogre::Any& import );

    /** Lets go of what is held and was not taken: a prepared mesh that was not loaded leaves the mesh manager. Render thread */
    void Release( void );

    private:

    COgreStagePreparedModel( const COgreStagePreparedModel& src );
    COgreStagePreparedModel& operator=( const COgreStagePreparedModel& src );

    private:

    Ogre::Any m_assimp;
    Ogre::MeshPtr m_mesh;
    bool m_valid;
    CORE::CString m_problem;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPREPAREDMODEL_H ? */
