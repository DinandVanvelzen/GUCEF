/*
 *  pluginglueOGRE: Whether a render target keeps high dynamic range colours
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H
#define GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"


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
 *  Decides whether the target a frame is drawn into holds high dynamic range colours. The HDR particle colours of GucefHdrColour
 *  and GucefParticleInstance (colours above 1 in a gamma encoded 8 bit particle colour with a scale) reach such a target in full;
 *  a target of 8 bits per channel gets them folded into the alpha (the brightest channel becomes 1, the alpha is multiplied with it),
 *  which keeps the light of an additive blend. The decision is the pixel format of the target: a floating point format is HDR.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CHdrRenderPath
{
    public:

    /** True for a render target with a floating point pixel format (the scene texture of the scene look compositor), false for the others and for none */
    static bool IsHdrTarget( const Ogre::RenderTarget* target );

    /** The value of the uniform that the sub render states set: 1 for an HDR target, 0 otherwise */
    static float GetOutputUniform( const Ogre::RenderTarget* target );

    private:

    CHdrRenderPath( void );
    ~CHdrRenderPath();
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H ? */
