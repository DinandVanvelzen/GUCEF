/*
 *  assetpluginUNITY: the Image and RawImage components as the look of widgets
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILTINSPRITES_H
#include "assetpluginUNITY_CUnityUiBuiltinSprites.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILTINSPRITES_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILTINSPRITES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#include "assetpluginUNITY_CUnityUiNumbers.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H ? */

#include "assetpluginUNITY_CUnityUiImageMapper.h"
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

const Float32 ReferencePixelsPerUnit = 100.0f;

/** The reference of the picture of the graphic: the sprite of an Image, the texture of a RawImage */
CUnityReference
GetPictureReference( const CUnityUiComponent& graphic )
{
    return graphic.GetReference( UNITYUI_RAWIMAGE == graphic.kind ? "m_Texture" : "m_Sprite" );
}

/** The type of an Image: 0 simple, 1 sliced, 2 tiled, 3 filled; a RawImage is simple */
Int32
GetImageType( const CUnityUiComponent& graphic )
{
    return UNITYUI_IMAGE == graphic.kind ? graphic.GetInt( "m_Type", 0 ) : 0;
}

const char*
GetFillMethodName( Int32 method )
{
    switch ( method )
    {
        case 0: return "Horizontal";
        case 1: return "Vertical";
        case 2: return "Radial90";
        case 3: return "Radial180";
        default: return "Radial360";
    }
}

/** The origin as the layout names it for the method of Unity (Horizontal, Vertical, Radial90, Radial180, Radial360) and the origin number */
const char*
GetFillOriginName( Int32 method, Int32 origin )
{
    static const char* const horizontal[] = { "Left", "Right" };
    static const char* const vertical[] = { "Bottom", "Top" };
    static const char* const radial90[] = { "BottomLeft", "TopLeft", "TopRight", "BottomRight" };
    static const char* const radial180[] = { "Bottom", "Left", "Top", "Right" };
    static const char* const radial360[] = { "Bottom", "Right", "Top", "Left" };
    if ( origin < 0 )
        origin = 0;
    switch ( method )
    {
        case 0: return horizontal[ origin > 1 ? 1 : origin ];
        case 1: return vertical[ origin > 1 ? 1 : origin ];
        case 2: return radial90[ origin > 3 ? 3 : origin ];
        case 3: return radial180[ origin > 3 ? 3 : origin ];
        default: return radial360[ origin > 3 ? 3 : origin ];
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CUnityUiImageMapper::GetColourText( const CUnityUiComponent& graphic )
{GUCEF_TRACE;

    Float32 colour[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    graphic.GetComponents( "m_Color", "rgba", colour );
    return CUnityUiNumbers::FormatColour( colour[ 0 ], colour[ 1 ], colour[ 2 ], colour[ 3 ] );
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiImageMapper::IsWhite( const CUnityUiComponent& graphic )
{GUCEF_TRACE;

    return "255,255,255,255" == GetColourText( graphic );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiImageMapper::GetImageAlias( CUnityUiBuildContext& context, const CUnityUiSprite& sprite )
{GUCEF_TRACE;

    if ( sprite.isBuiltin || !sprite.isResolved )
        return CORE::CString::Empty;
    CORE::CString vfsPath;
    const CORE::CString packPath = context.ResolvePackPath( sprite.textureGuid, vfsPath );
    return context.GetResources().AddImage( sprite, packPath.IsNULLOrEmpty() ? vfsPath : packPath );
}

/*-------------------------------------------------------------------------*/

EUnityUiImageLook
CUnityUiImageMapper::GetLook( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& graphic, CUnityUiSprite& sprite )
{GUCEF_TRACE;

    sprite = CUnityUiSprite();
    const CUnityReference reference = GetPictureReference( graphic );
    if ( !CUnityUiSprite::Resolve( context.GetProject(), reference, sprite ) )
        return UNITYUI_LOOK_BOX;

    if ( !sprite.isResolved )
    {
        context.Warn( node, "the picture " + reference.guid + " is not in the package: the graphic is drawn as a plain box of its colour" );
        return UNITYUI_LOOK_BOX;
    }
    if ( sprite.isBuiltin )
    {
        if ( UNITYUI_SHAPE_ROUNDEDBOX == sprite.builtin.shape || UNITYUI_SHAPE_CIRCLE == sprite.builtin.shape )
            return UNITYUI_LOOK_BOX;
        return UNITYUI_LOOK_NONE;
    }
    if ( UNITYUI_IMAGE == graphic.kind && 1 == GetImageType( graphic ) && sprite.HasBorder() )
        return UNITYUI_LOOK_NINESLICE;
    return UNITYUI_LOOK_PICTURE;
}

/*-------------------------------------------------------------------------*/

namespace {

/** The colour box of a graphic: its colour, and the rounded corners of a built-in sprite */
void
ApplyColourBox( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& graphic, const CUnityUiSprite& sprite, CORE::CDataNode& widget )
{GUCEF_TRACE;

    // a sliced image without its centre (Fill Center off) draws the border parts of its sprite only: a frame of the colour
    const bool withoutCentre = UNITYUI_IMAGE == graphic.kind && 1 == GetImageType( graphic ) && !graphic.GetBool( "m_FillCenter", true );
    const bool frame = withoutCentre && sprite.isBuiltin && UNITYUI_SHAPE_ROUNDEDBOX == sprite.builtin.shape;
    if ( frame )
    {
        // the 9-slice border of the sprite in canvas pixels: the sprite is drawn at the pixels per unit multiplier of the graphic
        const Float32 multiplier = graphic.GetFloat( "m_PixelsPerUnitMultiplier", 1.0f );
        bool rounded = false;
        const Int32 width = CUnityUiNumbers::RoundPixels( (Float32) sprite.builtin.border / ( multiplier > 0.0f ? multiplier : 1.0f ), &rounded );
        // the centre is see-through: set explicitly, so that the face a theme gives a button does not fill it
        context.SetProperty( widget, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
        context.SetProperty( widget, GUI::EWidgetProperty_BorderColour, CUnityUiImageMapper::GetColourText( graphic ) );
        context.SetIntProperty( widget, GUI::EWidgetProperty_BorderWidth, width );
        if ( rounded )
            context.NoteRounded();
    }
    else
    {
        context.SetProperty( widget, GUI::EWidgetProperty_BackgroundColour, CUnityUiImageMapper::GetColourText( graphic ) );
        if ( withoutCentre )
        {
            context.Approximate( node, "the sliced picture has no centre part (Fill Center off) and its border is not known: the layout draws the whole box" );
            context.AddFact( widget, "fillCenter", "false" );
        }
    }
    if ( !sprite.isBuiltin )
        return;

    if ( UNITYUI_SHAPE_ROUNDEDBOX == sprite.builtin.shape )
    {
        context.SetIntProperty( widget, GUI::EWidgetProperty_CornerRadii, sprite.builtin.cornerRadius );
        context.Approximate( node, CORE::CString( "the built-in sprite '" ) + sprite.builtin.name + "' is not in the pack: it is drawn as a rounded " + ( frame ? CORE::CString( "frame with border width " ) + CORE::Int32ToString( sprite.builtin.border ) : CORE::CString( "box" ) ) + " with corner radius " +
                                   CORE::Int32ToString( sprite.builtin.cornerRadius ) + " (the radius and the border of the editor's skin)" );
    }
    else
    if ( UNITYUI_SHAPE_CIRCLE == sprite.builtin.shape )
    {
        // the radius is clamped to half of the smaller side by the drawing: a radius of 4096 gives a disc or a pill at any size
        context.SetIntProperty( widget, GUI::EWidgetProperty_CornerRadii, 4096 );
        context.Approximate( node, CORE::CString( "the built-in sprite '" ) + sprite.builtin.name + "' is not in the pack: it is drawn as a rounded box with the largest corner radius (a disc for a square)" );
    }
}

}

/*-------------------------------------------------------------------------*/

void
CUnityUiImageMapper::ApplyBox( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& graphic, CORE::CDataNode& widget, GUI::EWidgetProperty imageProperty )
{GUCEF_TRACE;

    CUnityUiSprite sprite;
    const EUnityUiImageLook look = GetLook( context, node, graphic, sprite );
    if ( UNITYUI_LOOK_NONE == look )
    {
        context.Approximate( node, CORE::CString( "the built-in sprite '" ) + sprite.builtin.name + "' is drawn by the widget that owns it and has no look of its own here" );
        context.AddFact( widget, "builtinSprite", sprite.builtin.name );
        return;
    }
    if ( UNITYUI_LOOK_BOX == look )
    {
        ApplyColourBox( context, node, graphic, sprite, widget );
        return;
    }

    if ( GUI::EWidgetProperty_Unknown == imageProperty )
    {
        context.Approximate( node, "the widget has no picture of its own: the picture '" + sprite.name + "' of the graphic is not shown" );
        context.AddFact( widget, "picture", sprite.name );
        return;
    }
    const CORE::CString alias = GetImageAlias( context, sprite );
    context.SetProperty( widget, imageProperty, alias );
    if ( UNITYUI_LOOK_NINESLICE == look )
    {
        // the insets are the border of the sprite in canvas units: Unity draws it at the sprite's pixels per unit relative to the canvas'
        const Float32 multiplier = UNITYUI_IMAGE == graphic.kind ? graphic.GetFloat( "m_PixelsPerUnitMultiplier", 1.0f ) : 1.0f;
        const Float32 factor = ReferencePixelsPerUnit / ( ( sprite.pixelsPerUnit > 0.0f ? sprite.pixelsPerUnit : ReferencePixelsPerUnit ) * ( multiplier > 0.0f ? multiplier : 1.0f ) );
        bool rounded = false;
        const Int32 left = CUnityUiNumbers::RoundPixels( sprite.border[ 0 ] * factor, &rounded );
        const Int32 top = CUnityUiNumbers::RoundPixels( sprite.border[ 3 ] * factor, &rounded );
        const Int32 right = CUnityUiNumbers::RoundPixels( sprite.border[ 2 ] * factor, &rounded );
        const Int32 bottom = CUnityUiNumbers::RoundPixels( sprite.border[ 1 ] * factor, &rounded );
        context.SetProperty( widget, GUI::EWidgetProperty_ImageInsets, CORE::Int32ToString( left ) + "," + CORE::Int32ToString( top ) + "," + CORE::Int32ToString( right ) + "," + CORE::Int32ToString( bottom ) );
        if ( factor < 0.999f || factor > 1.001f )
        {
            context.Approximate( node, "the nine part border of the sprite is scaled by the pixels per unit of the sprite (" + CUnityUiNumbers::FormatFloat( sprite.pixelsPerUnit ) +
                                       ") against that of the canvas (100): the layout's insets are taken to be canvas pixels" );
            context.AddFact( widget, "pixelsPerUnitFactor", CUnityUiNumbers::FormatFloat( factor ) );
        }
        if ( rounded )
            context.NoteRounded();
        if ( UNITYUI_IMAGE == graphic.kind && !graphic.GetBool( "m_FillCenter", true ) )
        {
            context.Approximate( node, "the sliced picture has no centre part (Fill Center off): the layout draws the centre" );
            context.AddFact( widget, "fillCenter", "false" );
        }
    }
    if ( !IsWhite( graphic ) )
    {
        context.Approximate( node, "the colour of the graphic tints its picture: the widget has no tint for its background picture" );
        context.AddFact( widget, "tint", GetColourText( graphic ) );
    }
    if ( sprite.hasRect )
    {
        context.Approximate( node, "the sprite '" + sprite.name + "' is a part of its picture: a widget background picture has no rectangle, the whole picture is used" );
        context.AddFact( widget, "spriteRect", CUnityUiNumbers::FormatFloat( sprite.rect[ 0 ] ) + "," + CUnityUiNumbers::FormatFloat( sprite.rect[ 1 ] ) + "," +
                                               CUnityUiNumbers::FormatFloat( sprite.rect[ 2 ] ) + "," + CUnityUiNumbers::FormatFloat( sprite.rect[ 3 ] ) );
    }
    if ( UNITYUI_LOOK_PICTURE == look && UNITYUI_IMAGE == graphic.kind && ( 2 == GetImageType( graphic ) || 3 == GetImageType( graphic ) ) )
    {
        context.Approximate( node, CORE::CString( 2 == GetImageType( graphic ) ? "a tiled" : "a filled" ) + " picture is a background picture of a widget with children: it is drawn stretched" );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityUiImageMapper::ApplyPicture( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& graphic, CORE::CDataNode& widget )
{GUCEF_TRACE;

    CUnityUiSprite sprite;
    const EUnityUiImageLook look = GetLook( context, node, graphic, sprite );
    if ( UNITYUI_LOOK_NONE == look )
    {
        context.Approximate( node, CORE::CString( "the built-in sprite '" ) + sprite.builtin.name + "' is drawn by the widget that owns it and has no look of its own here" );
        context.AddFact( widget, "builtinSprite", sprite.builtin.name );
        return;
    }
    if ( UNITYUI_LOOK_BOX == look )
    {
        ApplyColourBox( context, node, graphic, sprite, widget );
        return;
    }

    const CORE::CString alias = GetImageAlias( context, sprite );
    context.SetProperty( widget, GUI::EWidgetProperty_Image, alias );

    // the part of the picture: the rectangle of a sprite sheet sprite, the UV rectangle of a RawImage; in pixels from the top left
    Float32 part[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    bool hasPart = false;
    if ( sprite.hasRect )
    {
        part[ 0 ] = sprite.rect[ 0 ];
        part[ 1 ] = sprite.rect[ 1 ];
        part[ 2 ] = sprite.rect[ 2 ];
        part[ 3 ] = sprite.rect[ 3 ];
        hasPart = true;
    }
    if ( UNITYUI_RAWIMAGE == graphic.kind )
    {
        Float32 uv[ 4 ] = { 0.0f, 0.0f, 1.0f, 1.0f };
        const CORE::CDataNode* uvMember = graphic.FindMember( "m_UVRect" );
        if ( GUCEF_NULL != uvMember )
        {
            uv[ 0 ] = CUnityYamlReader::GetFloat( *uvMember, "x", 0.0f );
            uv[ 1 ] = CUnityYamlReader::GetFloat( *uvMember, "y", 0.0f );
            uv[ 2 ] = CUnityYamlReader::GetFloat( *uvMember, "width", 1.0f );
            uv[ 3 ] = CUnityYamlReader::GetFloat( *uvMember, "height", 1.0f );
        }
        if ( uv[ 0 ] != 0.0f || uv[ 1 ] != 0.0f || uv[ 2 ] != 1.0f || uv[ 3 ] != 1.0f )
        {
            if ( sprite.textureWidth > 0 && sprite.textureHeight > 0 )
            {
                part[ 0 ] = uv[ 0 ] * (Float32) sprite.textureWidth;
                part[ 1 ] = uv[ 1 ] * (Float32) sprite.textureHeight;
                part[ 2 ] = uv[ 2 ] * (Float32) sprite.textureWidth;
                part[ 3 ] = uv[ 3 ] * (Float32) sprite.textureHeight;
                hasPart = true;
            }
            else
            {
                context.Approximate( node, "the UV rectangle of the RawImage needs the size of its picture, which could not be read: the whole picture is shown" );
                context.AddFact( widget, "uvRect", CUnityUiNumbers::FormatFloat( uv[ 0 ] ) + "," + CUnityUiNumbers::FormatFloat( uv[ 1 ] ) + "," +
                                                   CUnityUiNumbers::FormatFloat( uv[ 2 ] ) + "," + CUnityUiNumbers::FormatFloat( uv[ 3 ] ) );
            }
        }
    }
    if ( hasPart )
    {
        if ( sprite.textureHeight > 0 )
        {
            bool rounded = false;
            const Float64 top = (Float64) sprite.textureHeight - ( (Float64) part[ 1 ] + (Float64) part[ 3 ] );
            const Int32 x = CUnityUiNumbers::RoundPixels( part[ 0 ], &rounded );
            const Int32 y = CUnityUiNumbers::RoundPixels( top, &rounded );
            const Int32 w = CUnityUiNumbers::RoundPixels( part[ 2 ], &rounded );
            const Int32 h = CUnityUiNumbers::RoundPixels( part[ 3 ], &rounded );
            context.SetProperty( widget, GUI::EWidgetProperty_SubRect, CORE::Int32ToString( x ) + "," + CORE::Int32ToString( y ) + "," + CORE::Int32ToString( w ) + "," + CORE::Int32ToString( h ) );
            if ( rounded )
                context.NoteRounded();
        }
        else
        {
            context.Approximate( node, "the sprite '" + sprite.name + "' is a part of its picture and the size of the picture could not be read: the whole picture is shown" );
            context.AddFact( widget, "spriteRect", CUnityUiNumbers::FormatFloat( sprite.rect[ 0 ] ) + "," + CUnityUiNumbers::FormatFloat( sprite.rect[ 1 ] ) + "," +
                                                   CUnityUiNumbers::FormatFloat( sprite.rect[ 2 ] ) + "," + CUnityUiNumbers::FormatFloat( sprite.rect[ 3 ] ) );
        }
    }

    if ( !IsWhite( graphic ) )
        context.SetProperty( widget, GUI::EWidgetProperty_Tint, GetColourText( graphic ) );

    if ( UNITYUI_IMAGE != graphic.kind )
        return;

    const Int32 type = GetImageType( graphic );
    if ( 2 == type )
    {
        context.SetProperty( widget, GUI::EWidgetProperty_ScaleMode, "Tile" );
        if ( sprite.HasBorder() )
            context.Approximate( node, "a tiled picture with a nine part border tiles its centre in Unity: the layout tiles the whole picture" );
    }
    else
    if ( 3 == type )
    {
        const Int32 method = graphic.GetInt( "m_FillMethod", 4 );
        context.SetProperty( widget, GUI::EWidgetProperty_FillMethod, GetFillMethodName( method ) );
        context.SetFloatProperty( widget, GUI::EWidgetProperty_FillAmount, graphic.GetFloat( "m_FillAmount", 1.0f ) );
        context.SetProperty( widget, GUI::EWidgetProperty_FillOrigin, GetFillOriginName( method, graphic.GetInt( "m_FillOrigin", 0 ) ) );
        if ( method >= 2 )
            context.SetBoolProperty( widget, GUI::EWidgetProperty_FillClockwise, graphic.GetBool( "m_FillClockwise", true ) );
    }
    else
    if ( 1 == type && sprite.HasBorder() )
    {
        context.Approximate( node, "a sliced picture on a widget that is not a box is drawn stretched" );
    }
    if ( graphic.GetBool( "m_PreserveAspect", false ) && 3 != type && 2 != type )
        context.SetProperty( widget, GUI::EWidgetProperty_ScaleMode, "Fit" );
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
