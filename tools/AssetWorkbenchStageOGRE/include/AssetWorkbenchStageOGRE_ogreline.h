/*
 *  AssetWorkbenchStageOGRE: the names of the sources that the stage backends of both Ogre lines compile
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

#ifndef ASSETWORKBENCHSTAGEOGRE_OGRELINE_H
#define ASSETWORKBENCHSTAGEOGRE_OGRELINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#include "pluginglueOGRECOMMON_macros.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H ? */

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPARTICLESTEPPING_H
  #include "pluginglueOGRENEXT_COgreNextParticleStepping.h"
  #define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPARTICLESTEPPING_H
  #endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPARTICLESTEPPING_H ? */

  #ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
  #include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
  #define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
  #endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

  #ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
  #include "AssetWorkbenchStageOGRENEXT_macros.h"
  #define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
  #endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */
#else
  #ifndef GUCEF_PLUGINGLUE_OGRE_COGREPARTICLESTEPPING_H
  #include "pluginglueOGRE_COgreParticleStepping.h"
  #define GUCEF_PLUGINGLUE_OGRE_COGREPARTICLESTEPPING_H
  #endif /* GUCEF_PLUGINGLUE_OGRE_COGREPARTICLESTEPPING_H ? */

  #ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
  #include "pluginglueOGRE_COgreRenderContextScope.h"
  #define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
  #endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

  #ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
  #include "AssetWorkbenchStageOGRE_macros.h"
  #define ASSETWORKBENCHSTAGEOGRE_MACROS_H
  #endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The names of the sources that the stage backends of both Ogre lines compile from the folder of AssetWorkbenchStageOGRE.
 *  Each backend holds its own copy of these classes under the namespace of its line, so two backends in one process never
 *  define the same class.
 *
 *      ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE      the namespace within GUCEF of the classes of the backend
 *      ASSETWORKBENCHSTAGEOGRE_LINE_PUBLIC_CPP     the export macro of the classes of the backend
 */
#undef ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE
#undef ASSETWORKBENCHSTAGEOGRE_LINE_PUBLIC_CPP
#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #define ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE    ASSETWORKBENCHSTAGEOGRENEXT
  #define ASSETWORKBENCHSTAGEOGRE_LINE_PUBLIC_CPP   ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP
#else
  #define ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE    ASSETWORKBENCHSTAGEOGRE
  #define ASSETWORKBENCHSTAGEOGRE_LINE_PUBLIC_CPP   ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP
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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The classes of the line that the shared sources work with */
#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
class COgreNextWorkbenchStage;
class COgreNextStageScene;
typedef COgreNextWorkbenchStage TStageLineWorkbenchStage;
typedef COgreNextStageScene TStageLineScene;
typedef PLUGINGLUE::OGRENEXT::COgreNextParticleStepping TStageLineParticleStepping;
typedef PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope TStageLineRenderContextScope;
#else
class COgreWorkbenchStage;
class COgreStageScene;
typedef COgreWorkbenchStage TStageLineWorkbenchStage;
typedef COgreStageScene TStageLineScene;
typedef PLUGINGLUE::OGRE::COgreParticleStepping TStageLineParticleStepping;
typedef PLUGINGLUE::OGRE::COgreRenderContextScope TStageLineRenderContextScope;
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_OGRELINE_H ? */
