/*
 *  AssetWorkbenchLib: what a photo of the photobooth is made of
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

#include "AssetWorkbenchLib_CPhotoboothSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CPhotoboothSettings::DefaultSide;
const UInt32 CPhotoboothSettings::DefaultSupersample;
const UInt32 CPhotoboothSettings::DefaultMaxRenderTile;
const UInt32 CPhotoboothSettings::DefaultMaxOutputSide;

const CORE::CString CPhotoboothSettings::ConfigSectionName = "Photobooth";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
ReadText( const CORE::CDataNode& node, const char* name, const CORE::CString& fallback )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( fallback, true );
}

bool
ReadBool( const CORE::CDataNode& node, const char* name, bool fallback )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsBool( fallback, true );
}

UInt32
ReadUInt( const CORE::CDataNode& node, const char* name, UInt32 fallback )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsUInt32( fallback, true );
}

Float32
ReadFloat( const CORE::CDataNode& node, const char* name, Float32 fallback )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsFloat32( fallback, true );
}

void
SaveVector( CORE::CDataNode& node, const char* name, const Float32 values[ 3 ] )
{
    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL != list )
        for ( UInt32 i=0; i<3; ++i )
            list->AddValueAsChild( CORE::CVariant( values[ i ] ) );
}

/** The three numbers of a list; the values stay without one of three entries */
void
ReadVector( const CORE::CDataNode& node, const char* name, Float32 values[ 3 ] )
{
    const CORE::CDataNode* list = node.FindChild( name );
    if ( GUCEF_NULL == list || 3 != list->GetNrOfDirectChildNodes() )
        return;
    UInt32 i = 0;
    for ( CORE::CDataNode::const_iterator entry = list->ConstBegin(); entry != list->ConstEnd() && i<3; ++entry, ++i )
        values[ i ] = (*entry)->GetValue().AsFloat32( values[ i ], true );
}

/** "#rrggbbaa" */
CORE::CString
ColourText( const Float32 colour[ 4 ] )
{
    const char* const digits = "0123456789abcdef";
    CORE::CString text = "#";
    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 value = colour[ c ] > 0.0f ? ( colour[ c ] < 1.0f ? colour[ c ] : 1.0f ) : 0.0f;
        const UInt32 byte = (UInt32) ( value * 255.0f + 0.5f );
        text += digits[ byte >> 4 ];
        text += digits[ byte & 15 ];
    }
    return text;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothSettings::CPhotoboothSettings( void )
    : CORE::CIConfigurable()
    , width( DefaultSide )
    , height( DefaultSide )
    , supersample( DefaultSupersample )
    , projection( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE )
    , cameraFrame( CAMERAFRAME_AUTO )
    , cameraYaw( 35.0f )
    , cameraPitch( -15.0f )
    , cameraDistance( 4.2f )
    , cameraFieldOfView( 45.0f )
    , modelScale( 1.0f )
    , backgroundMode( BACKGROUNDMODE_COLOUR )
    , transparent( true )
    , backgroundImage()
    , imageFit( CPhotoBackgroundCompositor::IMAGEFIT_FILL )
    , lightRigName( "Three point" )
    , hasInlineLightRig( false )
    , inlineLightRig()
    , includeOverlays( false )
    , cookTarget()
    , outputFolder()
    , png( true )
    , separateMask( false )
    , dilateColour( true )
    , keepGlow( false )
    , mipsEnabled( false )
    , mipPngPerLevel( false )
    , mipGupImg( false )
    , mipDds( false )
    , mipKtx2( false )
    , mipChain()
    , ddsLegacyHeader( false )
    , sidecar( true )
    , motion()
    , sheet()
    , maxRenderTile( DefaultMaxRenderTile )
    , maxOutputSide( DefaultMaxOutputSide )
{GUCEF_TRACE;

    // #2b2e36ff
    backgroundColour[ 0 ] = 43.0f / 255.0f;
    backgroundColour[ 1 ] = 46.0f / 255.0f;
    backgroundColour[ 2 ] = 54.0f / 255.0f;
    backgroundColour[ 3 ] = 1.0f;
    for ( UInt32 i=0; i<3; ++i )
    {
        cameraTarget[ i ] = 0.0f;
        modelRotation[ i ] = 0.0f;
        modelOffset[ i ] = 0.0f;
    }

    // sprites do not tile, and their transparent pixels contribute no colour
    mipChain.filter = IMAGE::RESAMPLEFILTER_KAISER;
    mipChain.colourSpace = IMAGE::COLOURSPACE_SRGB;
    mipChain.wrapMode = IMAGE::WRAPMODE_CLAMP;
    mipChain.alphaCoverageCutoff = -1.0f;
    mipChain.minimumSize = 1;
    mipChain.alphaWeighted = true;
}

/*-------------------------------------------------------------------------*/

CPhotoboothSettings::~CPhotoboothSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothSettings::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( width < 1 || height < 1 || width > maxOutputSide || height > maxOutputSide )
    {
        reason = "the width and the height have to be 1 to " + CORE::UInt32ToString( maxOutputSide ) + " pixels, not " +
                 CORE::UInt32ToString( width ) + " x " + CORE::UInt32ToString( height );
        return false;
    }
    if ( 1 != supersample && 2 != supersample && 4 != supersample )
    {
        reason = "the supersample factor has to be 1, 2 or 4, not " + CORE::UInt32ToString( supersample );
        return false;
    }
    if ( 0 == maxRenderTile )
    {
        reason = "the render tile size is 0";
        return false;
    }
    for ( UInt32 c=0; c<4; ++c )
    {
        if ( !( backgroundColour[ c ] >= 0.0f && backgroundColour[ c ] <= 1.0f ) )
        {
            reason = "the background colour has a channel outside 0 to 1";
            return false;
        }
    }
    if ( BACKGROUNDMODE_IMAGE == backgroundMode && backgroundImage.IsNULLOrEmpty() )
    {
        reason = "the background is a picture and none is named";
        return false;
    }
    if ( !( modelScale > 0.0f ) )
    {
        reason = "the scale of the model has to be above 0";
        return false;
    }
    if ( motion.IsAnimated() )
    {
        if ( mipsEnabled )
        {
            reason = "an animated photo has no mip levels: name the sizes that are wanted as those of the sheet";
            return false;
        }
        if ( separateMask )
        {
            reason = "an animated photo has no separate mask: its files hold the alpha";
            return false;
        }
        return motion.IsValid( reason ) && sheet.IsValid( width, height, reason );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothSettings::HasAlpha( void ) const
{GUCEF_TRACE;

    return BACKGROUNDMODE_COLOUR == backgroundMode && transparent;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothSettings::NeedsMatte( void ) const
{GUCEF_TRACE;

    return BACKGROUNDMODE_IMAGE == backgroundMode || transparent || separateMask;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothSettings::SaveConfig( CORE::CDataNode& tree ) const
{GUCEF_TRACE;

    CORE::CDataNode* section = tree.Structure( ConfigSectionName, '/' );
    if ( GUCEF_NULL == section )
        return false;
    section->DelSubTree();
    section->SetAttribute( "width", width );
    section->SetAttribute( "height", height );
    section->SetAttribute( "supersample", supersample );
    section->SetAttribute( "projection", CORE::CString( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == projection ? "orthographic" : "perspective" ) );

    CORE::CDataNode* camera = section->AddChild( "camera", GUCEF_DATATYPE_OBJECT );
    camera->SetAttribute( "frame", CORE::CString( CAMERAFRAME_KEEP == cameraFrame ? "keep" : "auto" ) );
    SaveVector( *camera, "target", cameraTarget );
    camera->SetAttribute( "yaw", cameraYaw );
    camera->SetAttribute( "pitch", cameraPitch );
    camera->SetAttribute( "distance", cameraDistance );
    camera->SetAttribute( "fieldOfView", cameraFieldOfView );

    CORE::CDataNode* model = section->AddChild( "model", GUCEF_DATATYPE_OBJECT );
    SaveVector( *model, "rotation", modelRotation );
    SaveVector( *model, "offset", modelOffset );
    model->SetAttribute( "scale", modelScale );

    CORE::CDataNode* background = section->AddChild( "background", GUCEF_DATATYPE_OBJECT );
    background->SetAttribute( "mode", CORE::CString( BACKGROUNDMODE_IMAGE == backgroundMode ? "image" : "colour" ) );
    background->SetAttribute( "colour", ColourText( backgroundColour ) );
    background->SetAttribute( "transparent", transparent );
    background->SetAttribute( "image", backgroundImage );
    background->SetAttribute( "imageFit", CORE::CString( CPhotoBackgroundCompositor::GetFitName( imageFit ) ) );

    if ( hasInlineLightRig )
    {
        CORE::CDataNode* rig = section->AddChild( "lightRig", GUCEF_DATATYPE_OBJECT );
        if ( !inlineLightRig.SaveConfig( *rig->AddChild( CStageLightRig::RigNodeName, GUCEF_DATATYPE_OBJECT ) ) )
            return false;
    }
    else
        section->SetAttribute( "lightRig", lightRigName );
    section->SetAttribute( "includeOverlays", includeOverlays );

    CORE::CDataNode* output = section->AddChild( "output", GUCEF_DATATYPE_OBJECT );
    output->SetAttribute( "folder", outputFolder );
    if ( !cookTarget.IsNULLOrEmpty() )
        section->SetAttribute( "cookTarget", cookTarget );
    output->SetAttribute( "png", png );
    output->SetAttribute( "separateMask", separateMask );
    output->SetAttribute( "dilateColour", dilateColour );
    output->SetAttribute( "keepGlow", keepGlow );

    CORE::CDataNode* mips = section->AddChild( "mips", GUCEF_DATATYPE_OBJECT );
    mips->SetAttribute( "enabled", mipsEnabled );
    mips->SetAttribute( "pngPerLevel", mipPngPerLevel );
    mips->SetAttribute( "gupimg", mipGupImg );
    mips->SetAttribute( "dds", mipDds );
    mips->SetAttribute( "ktx2", mipKtx2 );
    if ( !mipChain.SaveConfig( *mips ) )
        return false;

    CORE::CDataNode* dds = section->AddChild( "dds", GUCEF_DATATYPE_OBJECT );
    dds->SetAttribute( "header", CORE::CString( ddsLegacyHeader ? "legacy" : "dx10" ) );
    section->SetAttribute( "sidecar", sidecar );
    return !motion.IsAnimated() || ( motion.SaveConfig( *section ) && sheet.SaveConfig( *section ) );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothSettings::Load( const CORE::CDataNode& tree, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CDataNode* section = tree.GetName() == ConfigSectionName ? &tree : tree.FindChild( ConfigSectionName );
    if ( GUCEF_NULL == section )
    {
        reason = "there is no section " + ConfigSectionName;
        return false;
    }
    CPhotoboothSettings loaded( *this );
    loaded.width = ReadUInt( *section, "width", width );
    loaded.height = ReadUInt( *section, "height", height );
    loaded.supersample = ReadUInt( *section, "supersample", supersample );
    const CORE::CString projectionName = ReadText( *section, "projection", CORE::CString::Empty );
    if ( projectionName == "orthographic" )
        loaded.projection = CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC;
    else
    if ( projectionName == "perspective" )
        loaded.projection = CWorkbenchViewLayout::PROJECTION_PERSPECTIVE;

    const CORE::CDataNode* camera = section->FindChild( "camera" );
    if ( GUCEF_NULL != camera )
    {
        const CORE::CString frame = ReadText( *camera, "frame", CORE::CString::Empty );
        loaded.cameraFrame = frame == "keep" ? CAMERAFRAME_KEEP : ( frame == "auto" ? CAMERAFRAME_AUTO : cameraFrame );
        ReadVector( *camera, "target", loaded.cameraTarget );
        loaded.cameraYaw = ReadFloat( *camera, "yaw", cameraYaw );
        loaded.cameraPitch = ReadFloat( *camera, "pitch", cameraPitch );
        loaded.cameraDistance = ReadFloat( *camera, "distance", cameraDistance );
        loaded.cameraFieldOfView = ReadFloat( *camera, "fieldOfView", cameraFieldOfView );
    }
    const CORE::CDataNode* model = section->FindChild( "model" );
    if ( GUCEF_NULL != model )
    {
        ReadVector( *model, "rotation", loaded.modelRotation );
        ReadVector( *model, "offset", loaded.modelOffset );
        loaded.modelScale = ReadFloat( *model, "scale", modelScale );
    }
    const CORE::CDataNode* background = section->FindChild( "background" );
    if ( GUCEF_NULL != background )
    {
        const CORE::CString mode = ReadText( *background, "mode", CORE::CString::Empty );
        loaded.backgroundMode = mode == "image" ? BACKGROUNDMODE_IMAGE : ( mode == "colour" ? BACKGROUNDMODE_COLOUR : backgroundMode );
        const CORE::CString colourText = ReadText( *background, "colour", CORE::CString::Empty );
        GUI::CColour colour;
        if ( !colourText.IsNULLOrEmpty() )
        {
            if ( !GUI::CColour::FromString( colourText, colour ) )
            {
                reason = "the background colour " + colourText + " is not a colour";
                return false;
            }
            loaded.backgroundColour[ 0 ] = (Float32) colour.r / 255.0f;
            loaded.backgroundColour[ 1 ] = (Float32) colour.g / 255.0f;
            loaded.backgroundColour[ 2 ] = (Float32) colour.b / 255.0f;
            loaded.backgroundColour[ 3 ] = (Float32) colour.a / 255.0f;
        }
        loaded.transparent = ReadBool( *background, "transparent", transparent );
        loaded.backgroundImage = ReadText( *background, "image", backgroundImage );
        const CORE::CString fit = ReadText( *background, "imageFit", CORE::CString::Empty );
        if ( !fit.IsNULLOrEmpty() && !CPhotoBackgroundCompositor::TryGetFit( fit, loaded.imageFit ) )
        {
            reason = "the fit mode " + fit + " is not one of fit, fill, stretch and centre";
            return false;
        }
    }
    // "lightRig" is the name of a rig, or a rig: a "LightRig" node or the members of one
    const CORE::CDataNode* rig = section->FindChild( "lightRig" );
    if ( GUCEF_NULL != rig && ( GUCEF_NULL != rig->FindChild( CStageLightRig::RigNodeName ) || GUCEF_NULL != rig->FindChild( CStageLightRig::LightListNodeName ) ||
                                !ReadText( *rig, "name", CORE::CString::Empty ).IsNULLOrEmpty() ) )
    {
        const CORE::CDataNode* held = rig->FindChild( CStageLightRig::RigNodeName );
        CORE::CDataNode node( GUCEF_NULL != held ? *held : *rig );
        node.SetName( CStageLightRig::RigNodeName );
        CStageLightRig read;
        if ( !read.LoadConfig( node ) )
        {
            reason = "the light rig of the settings cannot be read: it needs a name and at most " + CORE::UInt32ToString( CStageLightRig::MaxLights ) + " lights";
            return false;
        }
        loaded.hasInlineLightRig = true;
        loaded.inlineLightRig = read;
        loaded.lightRigName = read.name;
    }
    else
    {
        const CORE::CString rigName = ReadText( *section, "lightRig", CORE::CString::Empty );
        if ( !rigName.IsNULLOrEmpty() )
        {
            loaded.lightRigName = rigName;
            loaded.hasInlineLightRig = false;
        }
    }
    loaded.includeOverlays = ReadBool( *section, "includeOverlays", includeOverlays );
    loaded.cookTarget = ReadText( *section, "cookTarget", cookTarget ).Lowercase();
    const CORE::CDataNode* output = section->FindChild( "output" );
    if ( GUCEF_NULL != output )
    {
        loaded.outputFolder = ReadText( *output, "folder", outputFolder );
        loaded.png = ReadBool( *output, "png", png );
        loaded.separateMask = ReadBool( *output, "separateMask", separateMask );
        loaded.dilateColour = ReadBool( *output, "dilateColour", dilateColour );
        loaded.keepGlow = ReadBool( *output, "keepGlow", keepGlow );
    }
    const CORE::CDataNode* mips = section->FindChild( "mips" );
    if ( GUCEF_NULL != mips )
    {
        loaded.mipsEnabled = ReadBool( *mips, "enabled", mipsEnabled );
        loaded.mipPngPerLevel = ReadBool( *mips, "pngPerLevel", mipPngPerLevel );
        loaded.mipGupImg = ReadBool( *mips, "gupimg", mipGupImg );
        loaded.mipDds = ReadBool( *mips, "dds", mipDds );
        loaded.mipKtx2 = ReadBool( *mips, "ktx2", mipKtx2 );
        loaded.mipChain.LoadConfig( *mips );
    }
    const CORE::CDataNode* dds = section->FindChild( "dds" );
    if ( GUCEF_NULL != dds )
    {
        const CORE::CString header = ReadText( *dds, "header", CORE::CString::Empty );
        loaded.ddsLegacyHeader = header == "legacy" ? true : ( header == "dx10" ? false : ddsLegacyHeader );
    }
    loaded.sidecar = ReadBool( *section, "sidecar", sidecar );
    if ( !loaded.motion.Load( *section, reason ) || !loaded.sheet.Load( *section, reason ) )
        return false;
    if ( !loaded.IsValid( reason ) )
        return false;
    *this = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothSettings::LoadConfig( const CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CString reason;
    if ( Load( tree, reason ) )
        return true;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoboothSettings: The settings of the photobooth are not read: " << reason );
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPhotoboothSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPhotoboothSettings";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
