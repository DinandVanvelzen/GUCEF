/*
 *  assetpluginUNITY: the images and fonts a UI layout names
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIRESOURCES_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIRESOURCES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUISPRITE_H
#include "assetpluginUNITY_CUnityUiSprite.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUISPRITE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUISPRITE_H ? */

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

/**
 *  The images and fonts a layout names: the Resources node of the layout. An image is registered once per picture
 *  and gets an alias that is the same for the same input every time; the widgets name the alias. The paths are paths in the pack
 *  and the nodes carry the asset kind ("image", "font"), so that the cooker resolves them to the cooked files.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiResources
{
    public:

    CUnityUiResources( void );

    /** The alias of the picture of the sprite, registering it on first use; empty for a built-in sprite. The rectangle of a sprite of a sprite sheet is the business of the widget */
    CORE::CString AddImage( const CUnityUiSprite& sprite, const CORE::CString& packPath );

    /** The alias of a font file of the pack, registering it on first use */
    CORE::CString AddFont( const CORE::CString& packPath, const CORE::CString& vfsPath, const CORE::CString& guid );

    /** Whether the resources hold nothing */
    bool IsEmpty( void ) const;

    /** Writes the Resources node into the layout root, one Image node per image in registration order, then the Font nodes */
    void WriteTo( CORE::CDataNode& layoutRoot ) const;

    /** The files the resources name, as references of a data object (usesTexture for images, dependsOn for fonts) */
    void GetReferences( ASSETCONVERTER::CAssetReference::TReferenceVector& references ) const;

    private:

    class CImageEntry
    {
        public:
        CORE::CString alias;
        CORE::CString packPath;
        CORE::CString vfsPath;
        CORE::CString guid;
    };

    class CFontEntry
    {
        public:
        CORE::CString alias;
        CORE::CString packPath;
        CORE::CString vfsPath;
        CORE::CString guid;
    };

    CORE::CString MakeAlias( const CORE::CString& wanted );

    GUCEF::vector< CImageEntry > m_images;
    GUCEF::vector< CFontEntry > m_fonts;
    CORE::CString::StringMap m_imageByKey;
    CORE::CString::StringMap m_fontByKey;
    CORE::CString::StringSet m_aliases;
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIRESOURCES_H ? */
