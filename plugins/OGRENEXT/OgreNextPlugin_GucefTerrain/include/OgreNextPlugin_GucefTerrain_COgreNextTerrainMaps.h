/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMAPS_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMAPS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreTextureGpu.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H
#include "OgreNextPlugin_GucefTerrain_CTerrainHeightField.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#include "OgreNextPlugin_GucefTerrain_macros.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H ? */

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
 *  Makes the textures of a terrain from its heights and holes: arrays with one slice, as the slots of the PBS need them. Problems are in 'problem', the
 *  result is NULL then. The caller destroys the textures with the texture manager.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_EXPORT_CPP COgreNextTerrainMaps
{
    public:

    /** The largest side in texels that a texture can have on the render system */
    static UInt32 GetMaxSize( void );

    static Ogre::TextureGpu* CreateHeights( const CORE::CString& name, const CTerrainHeightField& field, CORE::CString& problem );

    /** The x and z of the normals, with smaller pictures for the distance: 16 bits with 0 at 32768, or 8 bits with a sign when the terrain is very large */
    static Ogre::TextureGpu* CreateNormals( const CORE::CString& name, const CTerrainHeightField& field, CORE::CString& problem );

    /** A value of 8 bits for each place, row by row */
    static Ogre::TextureGpu* CreateHoles( const CORE::CString& name, const UInt8* values, UInt32 columns, UInt32 rows, CORE::CString& problem );

    /** An array from a picture with its slices and mipmaps */
    static Ogre::TextureGpu* CreateArray( const CORE::CString& name, Ogre::Image2& image, CORE::CString& problem );

    static void Destroy( Ogre::TextureGpu*& texture );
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMAPS_H ? */
