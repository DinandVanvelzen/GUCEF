/*
 *  assetpluginUNITY: the text of the UI as the properties of layout widgets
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

#include <math.h>
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#include "assetpluginUNITY_CUnityYamlFile.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#include "assetpluginUNITY_CUnityUiNumbers.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H ? */

#include "assetpluginUNITY_CUnityUiTextMapper.h"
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

/** The member mapping with the font data of a legacy Text */
const CORE::CDataNode*
FontData( const CUnityUiComponent& text )
{
    return text.FindMember( "m_FontData" );
}

/** The alignment of a text as horizontal 0 left, 1 center, 2 right and vertical 0 top, 1 center, 2 bottom; false for a justified or flush alignment */
bool
GetAlignment( const CUnityUiComponent& text, Int32& horizontal, Int32& vertical, CORE::CString& detail )
{
    horizontal = 0;
    vertical = 0;
    bool exact = true;
    if ( UNITYUI_TEXT == text.kind )
    {
        const CORE::CDataNode* data = FontData( text );
        const Int32 anchor = GUCEF_NULL != data ? CUnityYamlReader::GetInt32( *data, "m_Alignment", 0 ) : 0;
        horizontal = anchor % 3;
        vertical = anchor / 3;
        return true;
    }

    // TextMeshPro: flags; the two halves in separate members since 2018, together in m_textAlignment before
    Int32 h = text.GetInt( "m_HorizontalAlignment", 0 );
    Int32 v = text.GetInt( "m_VerticalAlignment", 0 );
    if ( 0 == h && 0 == v && GUCEF_NULL != text.properties && CUnityYamlReader::HasScalar( *text.properties, "m_textAlignment" ) )
    {
        const Int32 combined = text.GetInt( "m_textAlignment", 257 );
        h = combined & 0xFF;
        v = combined & 0x3F00;
    }
    if ( 0 == h )
        h = 1;
    if ( 0 == v )
        v = 256;
    if ( 1 == h ) horizontal = 0;
    else if ( 2 == h ) horizontal = 1;
    else if ( 4 == h ) horizontal = 2;
    else if ( 8 == h ) { horizontal = 0; exact = false; detail = "justified"; }
    else if ( 16 == h ) { horizontal = 0; exact = false; detail = "flush"; }
    else if ( 32 == h ) { horizontal = 1; exact = false; detail = "geometry centred"; }
    if ( 256 == v ) vertical = 0;
    else if ( 512 == v ) vertical = 1;
    else if ( 1024 == v ) vertical = 2;
    else if ( 2048 == v ) { vertical = 2; exact = false; detail = "baseline"; }
    else if ( 4096 == v ) { vertical = 1; exact = false; detail = "midline"; }
    else if ( 8192 == v ) { vertical = 0; exact = false; detail = "capline"; }
    return exact;
}

const char*
HorizontalName( Int32 horizontal )
{
    return 0 == horizontal ? "Left" : ( 1 == horizontal ? "Center" : "Right" );
}

const char*
VerticalName( Int32 vertical )
{
    return 0 == vertical ? "Top" : ( 1 == vertical ? "Center" : "Bottom" );
}

/** The packed colour of a Color32 mapping ({rgba: 4294967295}: red in the lowest byte) as components 0 to 1 */
bool
GetColour32( const CUnityUiComponent& text, const char* name, Float32 values[ 4 ] )
{
    const CORE::CDataNode* member = text.FindMember( name );
    if ( GUCEF_NULL == member || !CUnityYamlReader::HasScalar( *member, "rgba" ) )
        return false;
    Int64 packed = 0;
    if ( !CUnityYamlReader::ParseInt64( CUnityYamlReader::GetString( *member, "rgba" ), packed ) )
        return false;
    values[ 0 ] = (Float32) ( packed & 0xFF ) / 255.0f;
    values[ 1 ] = (Float32) ( ( packed >> 8 ) & 0xFF ) / 255.0f;
    values[ 2 ] = (Float32) ( ( packed >> 16 ) & 0xFF ) / 255.0f;
    values[ 3 ] = (Float32) ( ( packed >> 24 ) & 0xFF ) / 255.0f;
    return true;
}

/** The source font file of a TextMeshPro font asset: the GUID of its .ttf or .otf */
CORE::CString
GetSourceFontGuid( CUnityProject& project, const CORE::CString& assetVfsPath )
{
    const CUnityYamlFile* file = project.GetYaml( assetVfsPath );
    const CUnityYamlDocument* document = GUCEF_NULL != file ? file->FindFirstOfClass( 114 ) : GUCEF_NULL;
    if ( GUCEF_NULL == document )
        return CORE::CString::Empty;
    CORE::CString guid = CUnityYamlReader::GetString( document->body, "m_SourceFontFileGUID" );
    if ( guid.IsNULLOrEmpty() )
        guid = CUnityReference::Get( document->body, "m_SourceFontFile" ).guid;
    // 32 zeros: a font asset made from a font that is not a file of the project
    bool allZero = true;
    for ( UInt32 c=0; c<guid.Length(); ++c )
        if ( '0' != guid[ c ] )
            allZero = false;
    return allZero ? CORE::CString::Empty : guid;
}

/** The name of the font resource of a text component, registering the font file in the layout; empty when the default font of the driver is used */
CORE::CString
ResolveFont( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& text )
{
    CUnityProject& project = context.GetProject();
    CUnityReference font;
    CORE::CString sourceGuid;
    if ( UNITYUI_TEXT == text.kind )
    {
        const CORE::CDataNode* data = FontData( text );
        font = GUCEF_NULL != data ? CUnityReference::Get( *data, "m_Font" ) : CUnityReference();
        if ( font.IsNull() || font.IsBuiltin() )
        {
            context.Approximate( node, "the text uses a built-in font of the editor, which is not in the pack: the default font of the GUI driver stands in" );
            return CORE::CString::Empty;
        }
        sourceGuid = font.guid;
    }
    else
    {
        font = text.GetReference( "m_fontAsset" );
        if ( font.IsNull() || font.IsBuiltin() )
        {
            context.Approximate( node, "the text has no TextMeshPro font asset: the default font of the GUI driver stands in" );
            return CORE::CString::Empty;
        }
        CORE::CString assetPath;
        if ( !project.ResolveGuid( font.guid, assetPath ) )
        {
            project.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindDependsOn, font.guid, true );
            context.Approximate( node, "the TextMeshPro font asset of the text is not in the package: the default font of the GUI driver stands in" );
            return CORE::CString::Empty;
        }
        project.AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, assetPath, font.guid, true );
        sourceGuid = GetSourceFontGuid( project, assetPath );
        if ( sourceGuid.IsNULLOrEmpty() )
        {
            context.Approximate( node, "the TextMeshPro font asset " + project.Describe( assetPath ) + " names no source font file: the default font of the GUI driver stands in" );
            return CORE::CString::Empty;
        }
    }

    CORE::CString vfsPath;
    const CORE::CString packPath = context.ResolvePackPath( sourceGuid, vfsPath );
    if ( packPath.IsNULLOrEmpty() )
    {
        project.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindDependsOn, sourceGuid, true );
        context.Approximate( node, "the font file of the text is not in the package: the default font of the GUI driver stands in" );
        return CORE::CString::Empty;
    }
    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath );
    if ( "ttf" != extension && "otf" != extension && "ttc" != extension )
    {
        context.Approximate( node, "the font " + packPath + " is not an outline font file (" + extension + "): the default font of the GUI driver stands in" );
        return CORE::CString::Empty;
    }
    project.AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, sourceGuid, true );
    return context.GetResources().AddFont( packPath, vfsPath, sourceGuid );
}

/** Whether a text holds something that looks like a rich text tag: '<' with a letter, '/' or '#' after it */
bool
HasRichTextTag( const CORE::CString& text )
{
    for ( UInt32 c=0; c+1<text.Length(); ++c )
    {
        if ( '<' != text[ c ] )
            continue;
        const char next = text[ c + 1 ];
        if ( ( next >= 'a' && next <= 'z' ) || ( next >= 'A' && next <= 'Z' ) || '/' == next || '#' == next )
            return true;
    }
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CUnityUiTextMapper::GetText( const CUnityUiComponent& text )
{GUCEF_TRACE;

    return text.GetString( UNITYUI_TEXT == text.kind ? "m_Text" : "m_text" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiTextMapper::GetColourText( const CUnityUiComponent& text )
{GUCEF_TRACE;

    Float32 colour[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    if ( UNITYUI_TMPTEXT == text.kind )
    {
        if ( !text.GetComponents( "m_fontColor", "rgba", colour ) && !GetColour32( text, "m_fontColor32", colour ) )
            text.GetComponents( "m_Color", "rgba", colour );
    }
    else
    {
        text.GetComponents( "m_Color", "rgba", colour );
    }
    return CUnityUiNumbers::FormatColour( colour[ 0 ], colour[ 1 ], colour[ 2 ], colour[ 3 ] );
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiTextMapper::IsCentered( const CUnityUiComponent& text )
{GUCEF_TRACE;

    Int32 horizontal = 0, vertical = 0;
    CORE::CString detail;
    return GetAlignment( text, horizontal, vertical, detail ) && 1 == horizontal && 1 == vertical;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiTextMapper::GetStyleText( const CUnityUiComponent& text )
{GUCEF_TRACE;

    CORE::CString words;
    const char* const names[ 7 ] = { "Bold", "Italic", "Underline", "Lower", "Upper", "SmallCaps", "Strike" };
    if ( UNITYUI_TEXT == text.kind )
    {
        // the legacy font style: 0 normal, 1 bold, 2 italic, 3 bold and italic
        const CORE::CDataNode* data = FontData( text );
        const Int32 style = GUCEF_NULL != data ? CUnityYamlReader::GetInt32( *data, "m_FontStyle", 0 ) : 0;
        if ( 1 == style || 3 == style )
            words = "Bold";
        if ( 2 == style || 3 == style )
            words += ( words.IsNULLOrEmpty() ? "" : "," ) + CORE::CString( "Italic" );
        return words;
    }
    // TextMeshPro: Bold 1, Italic 2, Underline 4, LowerCase 8, UpperCase 16, SmallCaps 32, Strikethrough 64
    const Int32 flags = text.GetInt( "m_fontStyle", 0 );
    for ( Int32 bit=0; bit<7; ++bit )
        if ( 0 != ( flags & ( 1 << bit ) ) )
            words += ( words.IsNULLOrEmpty() ? "" : "," ) + CORE::CString( names[ bit ] );
    return words;
}

/*-------------------------------------------------------------------------*/

void
CUnityUiTextMapper::ApplyStyle( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& text, CORE::CDataNode& widget, EUnityUiTextStyleSet set )
{GUCEF_TRACE;

    const bool isLegacy = UNITYUI_TEXT == text.kind;
    const CORE::CDataNode* data = FontData( text );

    const CORE::CString font = ResolveFont( context, node, text );
    context.SetProperty( widget, GUI::EWidgetProperty_Font, font );
    context.SetProperty( widget, GUI::EWidgetProperty_TextColour, GetColourText( text ) );

    // sizes: logical pixels, the layout scales them with the canvas
    const Float32 size = isLegacy ? (Float32) ( GUCEF_NULL != data ? CUnityYamlReader::GetInt32( *data, "m_FontSize", 14 ) : 14 ) : text.GetFloat( "m_fontSize", 36.0f );
    const bool autoFit = isLegacy ? ( GUCEF_NULL != data && CUnityYamlReader::GetBool( *data, "m_BestFit", false ) ) : text.GetBool( "m_enableAutoSizing", false );
    CORE::CString autoFitText;
    if ( autoFit )
    {
        const Float32 minimum = isLegacy ? (Float32) ( GUCEF_NULL != data ? CUnityYamlReader::GetInt32( *data, "m_MinSize", 10 ) : 10 ) : text.GetFloat( "m_fontSizeMin", 18.0f );
        const Float32 maximum = isLegacy ? (Float32) ( GUCEF_NULL != data ? CUnityYamlReader::GetInt32( *data, "m_MaxSize", 40 ) : 40 ) : text.GetFloat( "m_fontSizeMax", 72.0f );
        autoFitText = CORE::Int32ToString( CUnityUiNumbers::RoundPixels( minimum ) ) + "," + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( maximum ) );
    }
    const CORE::CString style = GetStyleText( text );

    // TextMeshPro spaces characters by hundredths of an em
    Float32 spacing = 0.0f;
    if ( !isLegacy )
        spacing = text.GetFloat( "m_characterSpacing", 0.0f ) * size * 0.01f;

    if ( UNITYUI_TEXTSTYLE_FULL == set )
    {
        context.SetIntProperty( widget, GUI::EWidgetProperty_FontSize, CUnityUiNumbers::RoundPixels( size ) );
        context.SetProperty( widget, GUI::EWidgetProperty_AutoFit, autoFitText );
        context.SetProperty( widget, GUI::EWidgetProperty_TextStyle, style );
        if ( spacing != 0.0f )
        {
            bool rounded = false;
            context.SetIntProperty( widget, GUI::EWidgetProperty_LetterSpacing, CUnityUiNumbers::RoundPixels( spacing, &rounded ) );
            if ( rounded )
                context.Approximate( node, "the character spacing is a whole number of pixels in the layout" );
        }
    }
    else
    {
        // the widget has the font and the colour only
        context.AddFact( widget, "fontSize", CUnityUiNumbers::FormatFloat( size ) );
        if ( !autoFitText.IsNULLOrEmpty() )
            context.AddFact( widget, "autoFit", autoFitText );
        if ( !style.IsNULLOrEmpty() )
            context.AddFact( widget, "textStyle", style );
        if ( spacing != 0.0f )
            context.AddFact( widget, "characterSpacing", CUnityUiNumbers::FormatFloat( spacing ) );
        context.Approximate( node, "the widget has no font size, style, spacing or auto size: they are kept as facts of the widget" );
    }

    // what no property exists for
    const Float32 lineSpacing = isLegacy ? ( GUCEF_NULL != data ? CUnityYamlReader::GetFloat( *data, "m_LineSpacing", 1.0f ) : 1.0f ) : text.GetFloat( "m_lineSpacing", 0.0f );
    if ( isLegacy ? lineSpacing != 1.0f : lineSpacing != 0.0f )
    {
        context.AddFact( widget, "lineSpacing", CUnityUiNumbers::FormatFloat( lineSpacing ) );
        context.Approximate( node, "the line spacing of the text has no property in the layout: kept as a fact of the widget" );
    }
    if ( !isLegacy )
    {
        if ( text.GetFloat( "m_wordSpacing", 0.0f ) != 0.0f )
        {
            context.AddFact( widget, "wordSpacing", CUnityUiNumbers::FormatFloat( text.GetFloat( "m_wordSpacing", 0.0f ) ) );
            context.Approximate( node, "the word spacing of the text has no property in the layout: kept as a fact of the widget" );
        }
        if ( text.GetFloat( "m_paragraphSpacing", 0.0f ) != 0.0f )
        {
            context.AddFact( widget, "paragraphSpacing", CUnityUiNumbers::FormatFloat( text.GetFloat( "m_paragraphSpacing", 0.0f ) ) );
            context.Approximate( node, "the paragraph spacing of the text has no property in the layout: kept as a fact of the widget" );
        }
        if ( text.GetBool( "m_enableVertexGradient", false ) )
        {
            context.AddFact( widget, "vertexGradient", "true" );
            context.Approximate( node, "the vertex gradient of the text has no property in the layout: the text has the plain colour" );
        }
        const CUnityReference material = text.GetReference( "m_sharedMaterial" );
        if ( !material.IsNull() )
            context.ApproximateLayout( "the materials of TextMeshPro texts (outline, underlay, glow, bevel) are not read: the text has its plain colour, shadow and outline of the Shadow and Outline components only" );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityUiTextMapper::ApplyLabel( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& text, CORE::CDataNode& widget, CUnityRectTransform& rect )
{GUCEF_TRACE;

    const bool isLegacy = UNITYUI_TEXT == text.kind;
    const CORE::CDataNode* data = FontData( text );

    const CORE::CString content = GetText( text );
    context.SetProperty( widget, GUI::EWidgetProperty_Text, content );
    ApplyStyle( context, node, text, widget, UNITYUI_TEXTSTYLE_FULL );

    Int32 horizontal = 0;
    Int32 vertical = 0;
    CORE::CString detail;
    if ( !GetAlignment( text, horizontal, vertical, detail ) )
    {
        context.AddFact( widget, "alignment", detail );
        context.Approximate( node, "the " + detail + " alignment of the text has no equivalent in the layout: the nearest plain alignment is used" );
    }
    context.SetProperty( widget, GUI::EWidgetProperty_HTextAlign, HorizontalName( horizontal ) );
    context.SetProperty( widget, GUI::EWidgetProperty_VTextAlign, VerticalName( vertical ) );

    // wrapping and overflow
    bool wrap = true;
    bool ellipsis = false;
    if ( isLegacy )
    {
        wrap = 0 == ( GUCEF_NULL != data ? CUnityYamlReader::GetInt32( *data, "m_HorizontalOverflow", 0 ) : 0 );
    }
    else
    {
        if ( GUCEF_NULL != text.properties && CUnityYamlReader::HasScalar( *text.properties, "m_TextWrappingMode" ) )
        {
            const Int32 mode = text.GetInt( "m_TextWrappingMode", 1 );
            wrap = 1 == mode || 2 == mode;
        }
        else
        {
            wrap = text.GetBool( "m_enableWordWrapping", true );
        }
        const Int32 overflow = text.GetInt( "m_overflowMode", 0 );
        ellipsis = 1 == overflow;
        if ( overflow >= 4 )
        {
            context.AddFact( widget, "overflowMode", CORE::Int32ToString( overflow ) );
            context.Approximate( node, "the scroll, page or linked overflow of the text has no equivalent in the layout: the text is cut at the edge" );
        }
    }
    context.SetBoolProperty( widget, GUI::EWidgetProperty_WordWrap, wrap );
    context.SetProperty( widget, GUI::EWidgetProperty_TextOverflow, ellipsis ? "EllipsisEnd" : "Clip" );

    // TextMeshPro margins: the text area is the rectangle less the margins, and so the widget is
    if ( !isLegacy )
    {
        Float32 margin[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        if ( text.GetComponents( "m_margin", "xyzw", margin ) && ( 0.0f != margin[ 0 ] || 0.0f != margin[ 1 ] || 0.0f != margin[ 2 ] || 0.0f != margin[ 3 ] ) )
            rect = rect.GetInset( margin[ 0 ], margin[ 1 ], margin[ 2 ], margin[ 3 ] );
    }

    const bool rich = isLegacy ? ( GUCEF_NULL == data || CUnityYamlReader::GetBool( *data, "m_RichText", true ) ) : text.GetBool( "m_isRichText", true );
    if ( rich && HasRichTextTag( content ) )
    {
        context.AddFact( widget, "richText", "true" );
        context.Approximate( node, "the text has rich text tags: the layout label shows the text as it is, the tags stay in it" );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityUiTextMapper::ApplyEffects( CUnityUiBuildContext& context, UInt32 node, CORE::CDataNode& widget )
{GUCEF_TRACE;

    const CUnityUiNodeInfo& info = context.GetTree().Get( node );
    const CUnityUiComponent* shadow = info.Find( UNITYUI_SHADOW );
    const CUnityUiComponent* outline = info.Find( UNITYUI_OUTLINE );
    for ( UInt32 pass=0; pass<2; ++pass )
    {
        const CUnityUiComponent* effect = 0 == pass ? shadow : outline;
        if ( GUCEF_NULL == effect || !effect->IsEnabled() )
            continue;
        Float32 colour[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.5f };
        Float32 distance[ 2 ] = { 1.0f, -1.0f };
        effect->GetComponents( "m_EffectColor", "rgba", colour );
        effect->GetComponents( "m_EffectDistance", "xy", distance );
        const CORE::CString colourText = CUnityUiNumbers::FormatColour( colour[ 0 ], colour[ 1 ], colour[ 2 ], colour[ 3 ] );
        if ( 0 == pass )
        {
            // Unity's y axis grows up
            context.SetProperty( widget, GUI::EWidgetProperty_TextShadowColour, colourText );
            context.SetProperty( widget, GUI::EWidgetProperty_TextShadowOffset, CORE::Int32ToString( CUnityUiNumbers::RoundPixels( distance[ 0 ] ) ) + "," + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( -distance[ 1 ] ) ) );
        }
        else
        {
            // the outline of Unity is four copies of the text moved by the distance in each direction: a stroke as wide as the larger distance
            const Float32 width = fabsf( distance[ 0 ] ) > fabsf( distance[ 1 ] ) ? fabsf( distance[ 0 ] ) : fabsf( distance[ 1 ] );
            context.SetProperty( widget, GUI::EWidgetProperty_TextOutlineColour, colourText );
            context.SetIntProperty( widget, GUI::EWidgetProperty_TextOutlineWidth, CUnityUiNumbers::RoundPixels( width ) < 1 ? 1 : CUnityUiNumbers::RoundPixels( width ) );
            context.Approximate( node, "the Outline component draws four offset copies of the text, the layout strokes the outline of the glyphs" );
        }
    }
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
