/*
 *  AssetWorkbenchLib: the material view: the materials of a script on a sphere, a cube or a plane, with their values in the inspector;
 *  what the engine does for it is done by the material preview of the stage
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_COGRESTAGEMATERIALPREVIEW_H
#include "AssetWorkbenchLib_COgreStageMaterialPreview.h"
#define ASSETWORKBENCHLIB_COGRESTAGEMATERIALPREVIEW_H
#endif /* ASSETWORKBENCHLIB_COGRESTAGEMATERIALPREVIEW_H ? */

#include "AssetWorkbenchLib_CMaterialView.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The keyword of a line in lower case and what follows it; comments and empty lines give an empty keyword */
void
SplitStatement( const CORE::CString& line, CORE::CString& keyword, CORE::CString& rest )
{
    keyword.Clear();
    rest.Clear();
    const CORE::CString text = line.ReplaceChar( '\t', ' ' ).Trim( true ).Trim( false );
    if ( text.IsNULLOrEmpty() || '#' == text[ 0 ] )
        return;
    const Int32 space = text.HasChar( ' ', true );
    keyword = ( space > 0 ? text.SubstrToIndex( (UInt32) space, true ) : text ).Lowercase();
    if ( space > 0 )
        rest = text.CutChars( (UInt32) space + 1, true ).Trim( true ).Trim( false );
}

/** The picture of a map statement below the folder: the last word after options, else the whole rest (names with spaces) */
CORE::CString
PictureOf( const CORE::CString& rest, const CORE::CString& folder )
{
    CORE::CString name = rest;
    if ( '-' == rest[ 0 ] )
    {
        const CORE::CString::StringVector words = rest.ParseElements( ' ', false );
        name = words.empty() ? CORE::CString::Empty : words.back();
    }
    name = name.ReplaceChar( '\\', '/' ).ReplaceChar( '"', '\'' );
    // a path of another computer: the file of that name beside the library
    if ( name.HasChar( ':' ) >= 0 || ( !name.IsNULLOrEmpty() && '/' == name[ 0 ] ) )
        name = CORE::ExtractFilename( name );
    return folder + name;
}

void
ReadColour( const CORE::CString& rest, Float32* colour )
{
    const CORE::CString::StringVector words = rest.ParseElements( ' ', false );
    for ( size_t i=0; i<3 && i<words.size(); ++i )
        colour[ i ] = CORE::StringToFloat( words[ i ], colour[ i ] );
    // one value is a grey
    if ( 1 == words.size() )
        colour[ 1 ] = colour[ 2 ] = colour[ 0 ];
}

/** A material of a Wavefront library as an Ogre material */
struct SWavefrontMaterial
{
    CORE::CString name;
    Float32 ambient[ 3 ];
    Float32 diffuse[ 3 ];
    Float32 specular[ 3 ];
    Float32 shininess;
    Float32 opacity;
    CORE::CString picture;

    SWavefrontMaterial( void ) : name(), shininess( 0.0f ), opacity( 1.0f ), picture()
    {
        for ( UInt32 i=0; i<3; ++i )
        {
            ambient[ i ] = 1.0f;
            diffuse[ i ] = 0.8f;
            specular[ i ] = 0.0f;
        }
    }

    static CORE::CString Colour( const Float32* c )
    {
        return CORE::FloatToString( c[ 0 ] ) + " " + CORE::FloatToString( c[ 1 ] ) + " " + CORE::FloatToString( c[ 2 ] );
    }

    void AppendTo( CORE::CString& script ) const
    {
        if ( name.IsNULLOrEmpty() )
            return;
        script += "material \"" + name + "\"\n{\n    technique\n    {\n        pass\n        {\n";
        script += "            ambient " + Colour( ambient ) + " 1\n";
        script += "            diffuse " + Colour( diffuse ) + " " + CORE::FloatToString( opacity ) + "\n";
        script += "            specular " + Colour( specular ) + " 1 " + CORE::FloatToString( shininess ) + "\n";
        if ( opacity < 1.0f )
            script += "            scene_blend alpha_blend\n            depth_write off\n";
        if ( !picture.IsNULLOrEmpty() )
            script += "            texture_unit\n            {\n                texture \"" + picture + "\"\n            }\n";
        script += "        }\n    }\n}\n";
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

EStagePrimitive
ToPrimitive( CMaterialView::EShape shape )
{
    switch ( shape )
    {
        case CMaterialView::SHAPE_SPHERE:   return STAGEPRIMITIVE_SPHERE;
        case CMaterialView::SHAPE_CUBE:     return STAGEPRIMITIVE_CUBE;
        default:                            return STAGEPRIMITIVE_PLANE;
    }
}

}

/*-------------------------------------------------------------------------*/

CMaterialView::CMaterialView( CWorkbenchStage& stage )
    : m_stage( stage )
    , m_preview( stage.CreateMaterialPreview() )
    , m_materialNames()
    , m_selectedMaterial()
    , m_groupName()
    , m_shape( SHAPE_SPHERE )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialView::~CMaterialView()
{GUCEF_TRACE;

    Unload();
    m_stage.DestroyObject( m_preview );
    m_preview = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CMaterialView::Unload( void )
{GUCEF_TRACE;

    m_preview->Clear();
    m_materialNames.clear();
    m_selectedMaterial.Clear();
}

/*-------------------------------------------------------------------------*/

CModelView&
CMaterialView::GetPreview( void )
{GUCEF_TRACE;

    // the stage of this view is a CWorkbenchStage, which makes the preview of the Ogre 1.x line
    return static_cast< COgreStageMaterialPreview* >( m_preview )->GetModelView();
}

/*-------------------------------------------------------------------------*/

CIStageMaterialPreview&
CMaterialView::GetPreviewObject( void )
{GUCEF_TRACE;

    return *m_preview;
}

/*-------------------------------------------------------------------------*/

void
CMaterialView::ParseMaterialNames( const CORE::CString& scriptText, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    const CORE::CString::StringVector lines = scriptText.ReplaceChar( '\r', '\n' ).ParseElements( '\n', false );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        CORE::CString line = lines[ i ].Trim( true ).Trim( false );
        if ( line.Length() < 10 || line.SubstrFromRange( 0, 9 ) != "material " )
            continue;
        line = line.CutChars( 9, true ).Trim( true ).Trim( false );
        // "material Name : Parent {" and quoted names: the name is the first word
        if ( line.Length() > 1 && '"' == line[ 0 ] )
        {
            const Int32 closing = line.HasChar( '"', 1, true );
            if ( closing > 1 )
                names.push_back( line.SubstrFromRange( 1, (UInt32) closing ) );
            continue;
        }
        UInt32 end = 0;
        while ( end < line.Length() && ' ' != line[ end ] && '\t' != line[ end ] && ':' != line[ end ] && '{' != line[ end ] )
            ++end;
        if ( end > 0 )
            names.push_back( line.SubstrFromRange( 0, end ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CMaterialView::ListWavefrontTextures( const CORE::CString& libraryText, const CORE::CString& textureFolder, CORE::CString::StringVector& files )
{GUCEF_TRACE;

    files.clear();
    const CORE::CString::StringVector lines = libraryText.ReplaceChar( '\r', '\n' ).ParseElements( '\n', false );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        CORE::CString keyword, rest;
        SplitStatement( lines[ i ], keyword, rest );
        if ( "map_kd" == keyword && !rest.IsNULLOrEmpty() )
            files.push_back( PictureOf( rest, textureFolder ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CMaterialView::TranslateWavefrontLibrary( const CORE::CString& libraryText        ,
                                          const CORE::CString& namePrefix         ,
                                          const CORE::CString& textureFolder      ,
                                          const CORE::CString::StringSet* textures,
                                          CORE::CString& script                   )
{GUCEF_TRACE;

    script.Clear();
    SWavefrontMaterial material;
    const CORE::CString::StringVector lines = libraryText.ReplaceChar( '\r', '\n' ).ParseElements( '\n', false );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        CORE::CString keyword, rest;
        SplitStatement( lines[ i ], keyword, rest );
        if ( "newmtl" == keyword && !rest.IsNULLOrEmpty() )
        {
            material.AppendTo( script );
            material = SWavefrontMaterial();
            material.name = namePrefix + "/" + rest.ReplaceChar( '"', '\'' );
        }
        else
        if ( "ka" == keyword )
            ReadColour( rest, material.ambient );
        else
        if ( "kd" == keyword )
            ReadColour( rest, material.diffuse );
        else
        if ( "ks" == keyword )
            ReadColour( rest, material.specular );
        else
        if ( "ns" == keyword )
            material.shininess = CORE::StringToFloat( rest, 0.0f );
        else
        if ( "d" == keyword )
            material.opacity = CORE::StringToFloat( rest, 1.0f );
        else
        if ( "tr" == keyword )
            material.opacity = 1.0f - CORE::StringToFloat( rest, 0.0f );
        else
        if ( "map_kd" == keyword && !rest.IsNULLOrEmpty() )
        {
            const CORE::CString picture = PictureOf( rest, textureFolder );
            if ( GUCEF_NULL == textures || textures->end() != textures->find( picture ) )
                material.picture = picture;
        }
    }
    material.AppendTo( script );
    return !script.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CMaterialView::LoadScript( const CORE::CString& groupName, const CORE::CString& scriptName )
{GUCEF_TRACE;

    Unload();
    CORE::CString::StringVector names;
    const bool shown = m_preview->ShowScript( groupName, scriptName, ToPrimitive( m_shape ), names );
    m_materialNames = names;
    if ( !shown || names.empty() )
        return false;
    m_groupName = groupName;
    m_selectedMaterial = names[ 0 ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialView::ShowMaterial( const CORE::CString& materialName, const CORE::CString& groupName )
{GUCEF_TRACE;

    if ( !m_preview->Show( groupName, materialName, ToPrimitive( m_shape ) ) )
        return false;
    m_selectedMaterial = materialName;
    m_groupName = groupName;
    if ( m_materialNames.empty() )
        m_materialNames.push_back( materialName );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CMaterialView::GetMaterialNames( void ) const
{GUCEF_TRACE;

    return m_materialNames;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMaterialView::GetSelectedMaterial( void ) const
{GUCEF_TRACE;

    return m_selectedMaterial;
}

/*-------------------------------------------------------------------------*/

void
CMaterialView::SetShape( EShape shape )
{GUCEF_TRACE;

    if ( (Int32) shape < 0 || (Int32) shape >= (Int32) SHAPE_COUNT || shape == m_shape )
        return;
    m_shape = shape;
    if ( !m_selectedMaterial.IsNULLOrEmpty() )
        m_preview->Show( m_groupName, m_selectedMaterial, ToPrimitive( m_shape ) );
}

/*-------------------------------------------------------------------------*/

CMaterialView::EShape
CMaterialView::GetShape( void ) const
{GUCEF_TRACE;

    return m_shape;
}

/*-------------------------------------------------------------------------*/

const char*
CMaterialView::GetShapeName( EShape shape )
{GUCEF_TRACE;

    switch ( shape )
    {
        case SHAPE_SPHERE:  return "Sphere";
        case SHAPE_CUBE:    return "Cube";
        default:            return "Plane";
    }
}

/*-------------------------------------------------------------------------*/

void
CMaterialView::WriteInspectorData( CORE::CDataNode& root ) const
{GUCEF_TRACE;

    m_preview->WriteInspectorData( root );
}

/*-------------------------------------------------------------------------*/

void
CMaterialView::GetInspectorDescriptors( GUI::CPropertyInspectorForm::TDescriptorMap& descriptors ) const
{GUCEF_TRACE;

    m_preview->GetInspectorDescriptors( descriptors );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialView::ApplyProperty( const CORE::CString& path, const CORE::CString& value )
{GUCEF_TRACE;

    return m_preview->ApplyProperty( path, value );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
