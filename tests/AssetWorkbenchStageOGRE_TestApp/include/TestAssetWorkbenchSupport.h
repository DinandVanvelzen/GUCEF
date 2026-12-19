/*
 *  AssetWorkbenchStageOGRE_TestApp: Test application for the stage backend of the asset workbench on Ogre 1.x (AssetWorkbenchStageOGRE)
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


#ifndef ASSETWORKBENCHSTAGEOGRE_TESTAPP_TESTSUPPORT_H
#define ASSETWORKBENCHSTAGEOGRE_TESTAPP_TESTSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreTexture.h>

// the support that the applications of the workbench share
#include "../../AssetWorkbenchLib_TestApp/include/TestAssetWorkbenchSupport.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H
#include "AssetWorkbenchStageOGRE_COgreStageScene.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H ? */

#ifndef GUIDRIVEROGRE_COGREWINDOWCONTEXT_H
#include "guidriverOgre_COgreWindowContext.h"
#define GUIDRIVEROGRE_COGREWINDOWCONTEXT_H
#endif /* GUIDRIVEROGRE_COGREWINDOWCONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF::GUIDRIVEROGRE::COgreWindowContext* AsOgreWindow( GUCEF::GUI::TWindowContextPtr window );

namespace GUCEF { namespace ASSETWORKBENCH { class CIWorkbenchStageBackend; } }

/** The stage backend of the cook target "ogre" that the library registers; the backend of the main test window */
GUCEF::ASSETWORKBENCH::CIWorkbenchStageBackend& GetOgreTestBackend( void );

namespace GUCEF { namespace ASSETWORKBENCH { class CAssetCapture; class CWorkbenchShell; class CModelView; class CSceneView; } }
namespace GUCEF { namespace ASSETWORKBENCHSTAGEOGRE { class COgreWorkbenchStage; class COgreStageEffectPreview; class COgreStageScene; } }
namespace Ogre { class Entity; }

/** The stage of a capture as the stage of the Ogre 1.x line, which the render tests inspect through its Ogre objects */
GUCEF::ASSETWORKBENCHSTAGEOGRE::COgreWorkbenchStage& OgreStageOf( GUCEF::ASSETWORKBENCH::CAssetCapture& capture );

/** The stage of a shell as the stage of the Ogre 1.x line */
GUCEF::ASSETWORKBENCHSTAGEOGRE::COgreWorkbenchStage& OgreStageOf( GUCEF::ASSETWORKBENCH::CWorkbenchShell& shell );

/** The effect preview of a shell as the preview of the Ogre 1.x line */
GUCEF::ASSETWORKBENCHSTAGEOGRE::COgreStageEffectPreview& OgreEffectsOf( GUCEF::ASSETWORKBENCH::CWorkbenchShell& shell );

/** The scene of a scene view as the scene of the Ogre 1.x line */
GUCEF::ASSETWORKBENCHSTAGEOGRE::COgreStageScene& OgreSceneOf( GUCEF::ASSETWORKBENCH::CSceneView& view );

/** The Ogre entity of the model that a model view shows; NULL when no model is loaded */
Ogre::Entity* OgreEntityOf( GUCEF::ASSETWORKBENCH::CModelView& view );


namespace GUCEF { namespace CORE { class CDataNode; } }
namespace GUCEF { namespace ASSETCONVERTER { class CAssetScene; } }

/**
 *  What a cooker of the tests builds in memory for the display of a rig edit: an Ogre mesh of the first submesh of the first mesh
 *  of the scene (positions, normals, indices, the weights as bone assignments) and a skeleton of the joints of its first skin, in
 *  the default resource group, named after 'prefix'; 'built' gets the entry the joint edit reads ("mesh" with name, mesh 0, skin 0
 *  and skeleton). False for a scene without a skinned mesh
 */
bool BuildTestOgreModel( const GUCEF::ASSETCONVERTER::CAssetScene& scene, const GUCEF::CORE::CString& prefix, GUCEF::CORE::CDataNode& built );

/** Removes the mesh and the skeleton of an entry of BuildTestOgreModel() */
void ReleaseTestOgreModel( const GUCEF::CORE::CDataNode& built );

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_TESTAPP_TESTSUPPORT_H ? */
