/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDMATERIAL_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDMATERIAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#include "animpluginOGRENEXT_macros.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"

namespace Ogre { class HlmsPbsDatablock; }
namespace GUCEF { namespace PLUGINGLUE { namespace OGRENEXT { class COgreNextHlmsPbs; class COgreNextObjectData; } } }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The materials of a COgreNextCrowd: copies of datablocks of the PBS of GUCEF with what the shaders need to pose the vertices from the baked frames and to show
 *  the values of a character. The frames are in the parameter buffer of the PBS, the values of a character in its record of the object data:
 *
 *      user values 0 to 3:     the frame of the clip, the frame of the clip before it, the weight of that one, the offset of the frames in the parameter buffer
 *      user values 4 to 7:     the tint and its strength, the glow and its strength
 *      user values 8 to 11:    how far the character is dissolved, the colour and the width of the outline, the vectors of a frame
 *      user value 12:          the grain of the dissolving
 *      user values 13 to 15:   free for the materials of the application
 *
 *  A copy keeps the material extension of its datablock, so a material graph can make the surface; a graph that moves vertices gets those of the bind pose, and what it
 *  moves them is added. The objects of the class belong to the thread that renders.
 */
class GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP COgreNextCrowdMaterial
{
    public:

    typedef PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs     THlms;
    typedef PLUGINGLUE::OGRENEXT::COgreNextObjectData  TObjectData;

    enum ELook
    {
        LOOK_SOLID = 0,     /**< the material of the character */
        LOOK_DISSOLVING,    /**< leaves pixels out, which costs the early depth test: only for characters that dissolve */
        LOOK_OUTLINE,       /**< the back faces, moved outwards, in the colour of the outline */
        LOOK_COUNT
    };

    /** Makes the copies. 'source' may go after that */
    COgreNextCrowdMaterial( THlms& hlms, const Ogre::HlmsPbsDatablock& source, const CORE::CString& name );

    /** No renderable may have a datablock of it any more */
    ~COgreNextCrowdMaterial();

    Ogre::HlmsPbsDatablock* GetDatablock( ELook look ) const;

    /** Writes the frames into a record. A weight of 0 for the frame before leaves its pose out */
    static void SetPose( TObjectData& data, Float32 frame, Float32 frameBefore, Float32 weightBefore );

    /** Writes where the frames are, in float4 values, and how many of them a frame has */
    static void SetFrames( TObjectData& data, UInt32 offset, UInt32 frameSize );

    /** Colours are linear, from 0 to 1. A strength of 1 multiplies the base colour with the tint, 0 leaves it */
    static void SetTint( TObjectData& data, const Ogre::ColourValue& colour, Float32 strength );

    /** What the surface emits: the colour times the strength */
    static void SetGlow( TObjectData& data, const Ogre::ColourValue& colour, Float32 strength );

    /** 0 for all of the character to 1 for nothing; 'grain' is the number of spots per unit of length of the mesh */
    static void SetDissolve( TObjectData& data, Float32 dissolve, Float32 grain );

    /** The width is a part of the distance to the camera, so it is the same on the screen near and far */
    static void SetOutline( TObjectData& data, const Ogre::ColourValue& colour, Float32 width );

    private:

    COgreNextCrowdMaterial( const COgreNextCrowdMaterial& src );              /**< not implemented */
    COgreNextCrowdMaterial& operator=( const COgreNextCrowdMaterial& src );   /**< not implemented */

    private:

    THlms& m_hlms;
    Ogre::HlmsPbsDatablock* m_datablocks[ LOOK_COUNT ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDMATERIAL_H ? */
