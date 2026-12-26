/*
 *  pluginglueOGRE_TestApp: Test application for the Ogre glue modules (pluginglueOGRE, OgrePlugin_GucefVFS, OgreCodec_GucefIMAGE)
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTTERRAINREFERENCE_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTTERRAINREFERENCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#include "OgreLineTestSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF_OGRELINE_TEST_NAMESPACE {

/**
 *  A terrain with hills, 2 x 2 pages, 4 layers of one colour each with the blends weight, height, height transition and alpha, and a hole, and what the
 *  terrain of Ogre 1.x shows of it. Both lines draw it with white ambient light only, so a pixel has the colour of its layer, and compare with that
 *  picture: a character for each pixel, a letter for each layer, a dot for the background and a question mark for a mix of layers.
 */
class CTerrainReference
{
    public:

    typedef GUCEF::PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainDefinition TDefinition;

    static const GUCEF::UInt32 PictureSize = 64;

    /** Writes the heights and pictures of the terrain into a directory */
    static bool WriteFiles( const GUCEF::CORE::CString& directory );

    static void GetDefinition( TDefinition& definition );

    /** The place of the camera and what it looks at. It has an angle of view of 45 degrees and an aspect ratio of 1 */
    static const GUCEF::Float32 Eye[ 3 ];
    static const GUCEF::Float32 Target[ 3 ];

    /** The character for a colour of the display, 0 to 255 for each channel */
    static char GetKind( const GUCEF::Int32 colour[ 3 ] );

    /** The share of the pixels that are another layer, or the background instead of a layer, than in the picture of Ogre 1.x. The mixed pixels of either one
     *  are left out. 'kinds' has PictureSize * PictureSize characters. 'mixed' is the share of those that are left out */
    static GUCEF::Float32 Compare( const GUCEF::CORE::CString& kinds, GUCEF::Float32& mixed );

    /** The characters as rows of text for the log */
    static GUCEF::CORE::CString GetRows( const GUCEF::CORE::CString& kinds );

    /** The height of the ground in metres at a vertex */
    static GUCEF::Float32 GetHeight( GUCEF::UInt32 column, GUCEF::UInt32 row );
};

} // namespace GUCEF_OGRELINE_TEST_NAMESPACE

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTTERRAINREFERENCE_H ? */
