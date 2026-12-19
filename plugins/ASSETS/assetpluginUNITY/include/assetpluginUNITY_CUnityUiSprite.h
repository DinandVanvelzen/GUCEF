/*
 *  assetpluginUNITY: the sprite of a UI graphic: its picture, rectangle, border and pixels per unit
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUISPRITE_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUISPRITE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILTINSPRITES_H
#include "assetpluginUNITY_CUnityUiBuiltinSprites.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILTINSPRITES_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILTINSPRITES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CUnityProject;

/**
 *  A sprite of a UI graphic as the layout needs it: the picture it is cut from, where, its nine-part border and its pixels per unit.
 *  A sprite is a texture importer object: the single sprite of a texture (file ID 21300000) takes the whole picture, the sprites
 *  of a sprite sheet (the .meta file's spriteSheet) each a rectangle of it. The sprites of the built-in UI skin are not in a pack.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiSprite
{
    public:

    bool isResolved;            /**< the reference is a built-in sprite or leads to a picture of the package */
    bool isBuiltin;
    CUnityUiBuiltinSprites::SInfo builtin;
    CORE::CString name;         /**< the name of the sprite, else of its picture */
    CORE::CString textureVfsPath;   /**< the picture the sprite is cut from, as a VFS path */
    CORE::CString textureGuid;
    bool hasRect;               /**< the sprite is a part of its picture (a sprite sheet) */
    Float32 rect[ 4 ];          /**< x, y (from the bottom), width, height in pixels of the picture */
    Float32 border[ 4 ];        /**< the nine-part border in pixels: left, bottom, right, top; all 0 for a sprite without one */
    Float32 pixelsPerUnit;      /**< 100 when the .meta file says nothing */
    UInt32 textureWidth;        /**< the size of the picture in pixels when its header could be read, else 0 */
    UInt32 textureHeight;

    CUnityUiSprite( void );

    /** Whether the sprite has a nine-part border */
    bool HasBorder( void ) const;

    /**
     *  Reads the sprite a reference names. 'project' resolves the GUID, reads the .meta file and records the dependency on the picture. False
     *  for a null reference; for a reference that cannot be resolved true with 'isResolved' false (reported by the caller).
     */
    static bool Resolve( CUnityProject& project, const CUnityReference& reference, CUnityUiSprite& sprite );

    /** The key that tells sprites apart in a layout: the picture and the rectangle */
    CORE::CString GetKey( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUISPRITE_H ? */
