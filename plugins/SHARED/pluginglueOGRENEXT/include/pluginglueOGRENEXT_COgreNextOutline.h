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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOUTLINE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOUTLINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgreColourValue.h"
#include "OgreGpuProgramParams.h"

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
 *  A flat line around the parts of objects that are behind something else, as a part of the last pass of a look (COgreNextSceneLook::GetOutline()).
 *
 *  An object has an outline when its render queue is V2Queue, or V1Queue for an object of the namespace v1. These objects are drawn once more, only their depth, into
 *  a texture of their own; where that depth lies behind the depth of the opaque scene the object is hidden. The scene therefore needs the pass of its depth, which the
 *  look adds when it has none. There is no pass before the first object with an outline and none with a strength of 0.
 *
 *  Objects in these queues have no blur of the light below the surface (COgreNextSubsurface).
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextOutline
{
    public:

    static const UInt8 V2Queue = 30;
    static const UInt8 V1Queue = 130;

    /** The depth of the objects with an outline alone */
    static const char* const DepthTextureName;

    COgreNextOutline( void );

    ~COgreNextOutline();

    /** 0 to 1; 1 at first */
    void SetStrength( Float32 strength );
    Float32 GetStrength( void ) const;

    /** A colour of the display, encoded in sRGB; white at first */
    void SetColour( const Ogre::ColourValue& colour );
    const Ogre::ColourValue& GetColour( void ) const;

    /** The pixels of the line, 1 to 8; 2 at first */
    void SetWidth( Float32 pixels );
    Float32 GetWidth( void ) const;

    /** How much of the colour the hidden part itself has, 0 to 1; 0.15 at first */
    void SetFill( Float32 fill );
    Float32 GetFill( void ) const;

    /** How many metres a part has to be behind the scene to be hidden; 0.1 at first */
    void SetTolerance( Float32 metres );
    Float32 GetTolerance( void ) const;

    /** Whether an outline can be needed: there is a strength, and there is an object in the queues or there was one since Reset() */
    bool UpdateObjects( Ogre::SceneManager& sceneManager );

    void Reset( void );

    static void AddTexture( Ogre::CompositorNodeDef& node );

    /** Sets the parameters of the shader GucefFinish with the outline */
    void SetParameters( Ogre::GpuProgramParameters& parameters, const Ogre::Camera& camera, bool isDrawn ) const;

    private:

    Float32 m_strength;
    Ogre::ColourValue m_colour;
    Float32 m_width;
    Float32 m_fill;
    Float32 m_tolerance;
    bool m_hasObjects;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOUTLINE_H ? */
