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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre {

class HlmsPbsDatablock;

}

namespace GUCEF {

namespace SFX { class CImpostorDefinition; }

namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextHlmsPbs;

/**
 *  Draws impostors: an object as one square that faces the camera and shows the views of an atlas (SFX::CImpostorDefinition, the files .gupimpostor), with the
 *  frames and the blending of SFX::CImpostorMath. With a normal atlas the PBS lights them like the object, without one they show their colour. They
 *  cast shadows as they look from the light.
 *
 *  The mesh is a square of four vertices with normals, whose first texture coordinates tell the corners: u to the right, v from the top. Its bounds have to be those of the
 *  sphere of the impostor. Items, instance batches and fields can have it; skeletons and poses do not work.
 *
 *  A material file names the definition in the member "gucef" (COgreNextGraphMaterials): "gucef" : { "impostor" : "tree_impostor.gupimpostor.json" }. The
 *  roughness, the metalness and the transparency are those of the datablock.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextImpostorMaterial
{
    public:

    /** Makes a datablock the material of an impostor. The atlases are in 'resourceGroup'. False with the reason; the datablock stays as it was then */
    static bool Apply( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock, const SFX::CImpostorDefinition& definition, const CORE::CString& resourceGroup, CORE::CString& problem );

    /** The same with a definition that is a file of the resource group; its codec is that of its last extension */
    static bool Apply( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock, const CORE::CString& definitionResource, const CORE::CString& resourceGroup, CORE::CString& problem );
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H ? */
