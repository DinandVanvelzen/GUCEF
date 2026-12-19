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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CPACKINDEXIMAGEPROBE_H
#include "AssetConverterLib_CPackIndexImageProbe.h"
#define ASSETCONVERTERLIB_CPACKINDEXIMAGEPROBE_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXIMAGEPROBE_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMETA_H
#include "assetpluginUNITY_CUnityMeta.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMETA_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMETA_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#include "assetpluginUNITY_CUnityUiNumbers.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H ? */

#include "assetpluginUNITY_CUnityUiSprite.h"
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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Int64 SingleSpriteFileId = 21300000;

/** The four numbers x, y, z, w of a mapping member */
bool
GetVector4( const CORE::CDataNode& mapping, const char* key, Float32 values[ 4 ] )
{
    return CUnityYamlReader::GetComponents( mapping, key, "xyzw", values );
}

/** The sprite entry of the sprite sheet of a texture importer that a file ID names, NULL when there is none */
const CORE::CDataNode*
FindSheetSprite( const CORE::CDataNode& importer, Int64 fileId, const CUnityMeta& meta )
{
    const CORE::CDataNode* sheet = importer.FindChild( "spriteSheet" );
    const CORE::CDataNode* list = GUCEF_NULL != sheet ? sheet->FindChild( "sprites" ) : GUCEF_NULL;
    CUnityYamlReader::TNodeList sprites;
    CUnityYamlReader::GetItems( list, sprites );
    if ( sprites.empty() )
        return GUCEF_NULL;

    // the ID of the sprite is its internalID; textures of older editors name it by the ID table and the name of the sprite
    for ( size_t s=0; s<sprites.size(); ++s )
    {
        Int64 internalId = 0;
        if ( CUnityYamlReader::ParseInt64( CUnityYamlReader::GetString( *sprites[ s ], "internalID" ), internalId ) && internalId == fileId )
            return sprites[ s ];
    }
    CUnityMeta::SIdEntry entry;
    if ( meta.TryGetIdEntry( fileId, entry ) )
        for ( size_t s=0; s<sprites.size(); ++s )
            if ( CUnityYamlReader::GetString( *sprites[ s ], "name" ) == entry.name )
                return sprites[ s ];
    // the recycle IDs of the first editors are 21300000 + 2 * the index of the sprite
    if ( fileId >= SingleSpriteFileId && 0 == ( fileId - SingleSpriteFileId ) % 2 )
    {
        const Int64 index = ( fileId - SingleSpriteFileId ) / 2;
        if ( index >= 0 && index < (Int64) sprites.size() )
            return sprites[ (size_t) index ];
    }
    return GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityUiSprite::CUnityUiSprite( void )
    : isResolved( false )
    , isBuiltin( false )
    , builtin()
    , name()
    , textureVfsPath()
    , textureGuid()
    , hasRect( false )
    , pixelsPerUnit( 100.0f )
    , textureWidth( 0 )
    , textureHeight( 0 )
{GUCEF_TRACE;

    builtin.fileId = 0;
    builtin.name = "";
    builtin.shape = UNITYUI_SHAPE_UNKNOWN;
    builtin.cornerRadius = 0;
    builtin.border = 0;
    for ( UInt32 i=0; i<4; ++i )
        rect[ i ] = border[ i ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiSprite::HasBorder( void ) const
{GUCEF_TRACE;

    return border[ 0 ] > 0.0f || border[ 1 ] > 0.0f || border[ 2 ] > 0.0f || border[ 3 ] > 0.0f;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiSprite::GetKey( void ) const
{GUCEF_TRACE;

    if ( isBuiltin )
        return "builtin:" + CORE::Int64ToString( builtin.fileId );
    CORE::CString key = textureVfsPath;
    if ( hasRect )
        key += "#" + CUnityUiNumbers::FormatPair( rect[ 0 ], rect[ 1 ] ) + "," + CUnityUiNumbers::FormatPair( rect[ 2 ], rect[ 3 ] );
    return key;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiSprite::Resolve( CUnityProject& project, const CUnityReference& reference, CUnityUiSprite& sprite )
{GUCEF_TRACE;

    sprite = CUnityUiSprite();
    if ( reference.IsNull() )
        return false;

    if ( reference.IsBuiltin() )
    {
        sprite.isBuiltin = true;
        sprite.isResolved = true;
        if ( !CUnityUiBuiltinSprites::Find( reference.fileId, sprite.builtin ) )
        {
            sprite.builtin.fileId = reference.fileId;
            sprite.builtin.name = "built-in sprite";
        }
        sprite.name = sprite.builtin.name;
        return true;
    }

    CORE::CString path;
    if ( !project.ResolveGuid( reference.guid, path ) )
    {
        project.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, reference.guid, true );
        return true;
    }
    project.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, path, reference.guid, true );
    sprite.isResolved = true;
    sprite.textureVfsPath = path;
    sprite.textureGuid = reference.guid;
    sprite.name = ASSETCONVERTER::CVfsPaths::StemOf( path );

    UInt32 channels = 0;
    UInt32 depth = 0;
    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( path );
    if ( ASSETCONVERTER::CPackIndexImageProbe::IsSupported( extension ) )
        ASSETCONVERTER::CPackIndexImageProbe::Probe( path, extension, sprite.textureWidth, sprite.textureHeight, channels, depth );

    const CUnityMeta* meta = project.GetMeta( path );
    const CORE::CDataNode* importer = GUCEF_NULL != meta ? meta->root.FindChild( meta->importerType.IsNULLOrEmpty() ? CORE::CString( "TextureImporter" ) : meta->importerType ) : GUCEF_NULL;
    if ( GUCEF_NULL == importer )
        return true;

    Float32 pixels = CUnityYamlReader::GetFloat( *importer, "spritePixelsToUnits", 100.0f );
    sprite.pixelsPerUnit = pixels > 0.0f ? pixels : 100.0f;
    const CORE::CDataNode* entry = reference.fileId != SingleSpriteFileId ? FindSheetSprite( *importer, reference.fileId, *meta ) : GUCEF_NULL;
    if ( GUCEF_NULL != entry )
    {
        const CORE::CString entryName = CUnityYamlReader::GetString( *entry, "name" );
        if ( !entryName.IsNULLOrEmpty() )
            sprite.name = entryName;
        const CORE::CDataNode* rect = entry->FindChild( "rect" );
        if ( GUCEF_NULL != rect )
        {
            sprite.hasRect = true;
            sprite.rect[ 0 ] = CUnityYamlReader::GetFloat( *rect, "x", 0.0f );
            sprite.rect[ 1 ] = CUnityYamlReader::GetFloat( *rect, "y", 0.0f );
            sprite.rect[ 2 ] = CUnityYamlReader::GetFloat( *rect, "width", 0.0f );
            sprite.rect[ 3 ] = CUnityYamlReader::GetFloat( *rect, "height", 0.0f );
        }
        GetVector4( *entry, "border", sprite.border );
    }
    else
    {
        GetVector4( *importer, "spriteBorder", sprite.border );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
