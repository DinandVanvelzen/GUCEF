/*
 *  pluginglueOGRE: The plain values of a material without a graph that can change while it is drawn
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
#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALFACTORS_H
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALFACTORS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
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
 *  Reads and writes the factors of a material without a graph by the names of SFX::CLevelSequenceDefinition: "baseColorFactor" (r, g, b, the
 *  opacity), "emissiveFactor" (r, g, b), "metallicFactor" and "roughnessFactor". Colours are linear. The values are those of the passes, which the
 *  programs read as uniforms: no program is made again.
 *
 *  A pass with the metal roughness lighting holds them encoded with a gamma of 2.2, one lit per vertex divided by pi or as they are, and
 *  one without lighting only has a base colour, with the state CSurfaceFactorSubRenderState. A metal-roughness texture that the lighting
 *  stage reads takes the place of the metallic and the roughness factor.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CMaterialFactors
{
    public:

    /** The value of a factor. False for a material that is not there, a factor of another name or one that the material does not have as a value */
    static bool GetValue( const CORE::CString& material, const CORE::CString& factor, Float32 value[ 4 ] );

    /** Gives a factor another value, for all that has the material. False as GetValue() */
    static bool SetValue( const CORE::CString& material, const CORE::CString& factor, const Float32 value[ 4 ] );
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALFACTORS_H ? */
