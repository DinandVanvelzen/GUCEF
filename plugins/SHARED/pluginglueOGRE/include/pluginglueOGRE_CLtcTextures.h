/*
 *  pluginglueOGRE: the textures of the linearly transformed cosines table of the GGX BRDF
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLTCTEXTURES_H
#define GUCEF_PLUGINGLUE_OGRE_CLTCTEXTURES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The three float textures of the rect area light shading of the lighting state (GucefPbr.glsl, GUCEF_PBR_RectLight): the
 *  matrices of the fit of the GGX BRDF (RGBA), its magnitude and Fresnel terms (RGBA, red and green) and the table of the
 *  horizon clipped sphere (R), all from MATERIAL::CLtcTable::GetShared(). The textures are made in the internal resource
 *  group of Ogre the first time a pass with rect lights needs them (the fit is made at that moment, once per process) and
 *  stay as long as the render system. Used on the render thread.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CLtcTextures
{
    public:

    static const char* const MatrixTextureName;     /**< "GucefLtcMatrix" */
    static const char* const BrdfTextureName;       /**< "GucefLtcBrdf" */
    static const char* const SphereTextureName;     /**< "GucefLtcSphere" */

    /** Makes the textures when they are not there; false with 'problem' when the render system cannot hold float textures or does not exist */
    static bool Ensure( CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CLTCTEXTURES_H ? */
