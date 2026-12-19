/*
 *  AssetWorkbenchStageOGRE: what the effect and particle previews need of the Ogre line they are compiled for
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

#ifndef ASSETWORKBENCHSTAGEOGRE_CSTAGEEFFECTLINE_H
#define ASSETWORKBENCHSTAGEOGRE_CSTAGEEFFECTLINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Ogre.h>
#include <OgreParticleSystem.h>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_OGRELINE_H
#include "AssetWorkbenchStageOGRE_ogreline.h"
#define ASSETWORKBENCHSTAGEOGRE_OGRELINE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_OGRELINE_H ? */

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHSTAGE_H
  #include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchStage.h"
  #define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHSTAGE_H
  #endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHSTAGE_H ? */

  #ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESCENE_H
  #include "AssetWorkbenchStageOGRENEXT_COgreNextStageScene.h"
  #define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESCENE_H
  #endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESCENE_H ? */
#else
  #ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
  #include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
  #define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
  #endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

  #ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H
  #include "AssetWorkbenchStageOGRE_COgreStageScene.h"
  #define ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H
  #endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H ? */
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the sources of the effect and particle previews, which the backends of both Ogre lines compile, need of the line they
 *  are compiled for and what the two lines do differently. It is an internal class of each backend, defined in
 *  AssetWorkbenchStageOGRE_CStageEffectLine.cpp for Ogre 1.x and in AssetWorkbenchStageOGRENEXT_CStageEffectLine.cpp for OgreNext.
 *
 *  The functions that make or destroy something throw the exceptions of Ogre.
 */
class CStageEffectLine
{
    public:

    typedef GUCEF::vector< Ogre::ParticleSystem* > TParticleSystemVector;
    typedef GUCEF::vector< Ogre::SceneNode* > TSceneNodeVector;

    /** Reads the material scripts of the folder of a file of a resource group, each once per group; the number of scripts there */
    static UInt32 LoadMaterialScriptsNear( const CORE::CString& group, const CORE::CString& fileName );

    /** Reads the material scripts among cooked files by their names below the root of the group, each once per group; the number of scripts */
    static UInt32 LoadCookedMaterialScripts( const CORE::CString& group, const CORE::CString& resourceRoot, const CORE::CString::StringVector& files );

    /** A particle system of a template, not attached to a node; the name is unique in the scene manager */
    static Ogre::ParticleSystem* CreateParticleSystem( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& templateName );

    /** A child node that can be moved, at a position relative to its parent */
    static Ogre::SceneNode* CreateNode( Ogre::SceneNode& parent, const Ogre::Vector3& position );

    /** The scene nodes right below a node */
    static void GetChildren( Ogre::SceneNode& node, TSceneNodeVector& children );

    /** The position of a node in the world, up to date also when nothing was drawn since it moved */
    static Ogre::Vector3 GetWorldPosition( const Ogre::Node& node );

    static Ogre::Vector3 GetWorldScale( const Ogre::Node& node );

    /** A position relative to a node as a position in the world */
    static Ogre::Vector3 ToWorld( const Ogre::Node& node, const Ogre::Vector3& position );

    /** The box of the particles of a system in the world; false for one that has no bounds or endless ones */
    static bool GetWorldBox( Ogre::ParticleSystem& system, Ogre::AxisAlignedBox& box );

    /** The particle systems of a scene manager that are visible and attached to a node */
    static void GetPlacedSystems( Ogre::SceneManager& sceneManager, TParticleSystemVector& systems );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_CSTAGEEFFECTLINE_H ? */
