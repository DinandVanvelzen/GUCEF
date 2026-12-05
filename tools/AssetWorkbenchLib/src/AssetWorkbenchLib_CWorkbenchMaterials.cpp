/*
 *  AssetWorkbenchLib: the materials and textures the views draw with themselves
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

#include <ctype.h>
#include <string.h>
#include <Ogre.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETWORKBENCHLIB_CSKINWEIGHTDISPLAY_H
#include "AssetWorkbenchLib_CSkinWeightDisplay.h"
#define ASSETWORKBENCHLIB_CSKINWEIGHTDISPLAY_H
#endif /* ASSETWORKBENCHLIB_CSKINWEIGHTDISPLAY_H ? */

#include "AssetWorkbenchLib_CWorkbenchMaterials.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CWorkbenchMaterials::LinesMaterialName = "AssetWorkbench/Lines";
const CORE::CString CWorkbenchMaterials::UvCheckerMaterialName = "AssetWorkbench/UvChecker";
const CORE::CString CWorkbenchMaterials::VertexColoursMaterialName = "AssetWorkbench/VertexColours";
const CORE::CString CWorkbenchMaterials::UvCheckerTextureName = "AssetWorkbench/UvChecker";
const CORE::CString CWorkbenchMaterials::TransparencyCheckerMaterialName = "AssetWorkbench/TransparencyChecker";
const CORE::CString CWorkbenchMaterials::TransparencyCheckerTextureName = "AssetWorkbench/TransparencyChecker";
const CORE::CString CWorkbenchMaterials::WeightHeatMaterialName = "AssetWorkbench/WeightHeat";
const CORE::CString CWorkbenchMaterials::WeightRampTextureName = "AssetWorkbench/WeightRamp";
const CORE::CString CWorkbenchMaterials::DominantBoneMaterialName = "AssetWorkbench/DominantBone";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A square checkerboard of 8 x 8 cells that runs from dark to light in u and from red to green in v */
void
MakeCheckerImage( Ogre::Image& image )
{GUCEF_TRACE;

    const UInt32 size = 256;
    const UInt32 cells = 8;
    const Ogre::PixelFormat format = Ogre::PF_BYTE_RGBA;
    image.create( format, size, size );
    UInt8* data = image.getData();
    for ( UInt32 y=0; y<size; ++y )
    {
        for ( UInt32 x=0; x<size; ++x )
        {
            const UInt32 cellX = x * cells / size;
            const UInt32 cellY = y * cells / size;
            const bool dark = 0 != ( ( cellX + cellY ) & 1 );
            const Float32 u = (Float32) x / (Float32) size;
            const Float32 v = (Float32) y / (Float32) size;
            const Float32 shade = dark ? 0.55f : 1.0f;
            UInt8* pixel = data + ( y * size + x ) * 4;
            pixel[ 0 ] = (UInt8) ( 255.0f * shade * ( 0.35f + 0.65f * u ) );
            pixel[ 1 ] = (UInt8) ( 255.0f * shade * ( 0.35f + 0.65f * v ) );
            pixel[ 2 ] = (UInt8) ( 255.0f * shade * 0.45f );
            pixel[ 3 ] = 255;
        }
    }
}

/** The colour ramp of the heat map of skin weights from 0 (left) to 1 (right), darkened at every tenth: the contour lines */
void
MakeWeightRampImage( Ogre::Image& image )
{GUCEF_TRACE;

    const UInt32 width = 512;
    const UInt32 height = 4;
    image.create( Ogre::PF_BYTE_RGBA, width, height );
    UInt8* data = image.getData();
    for ( UInt32 x=0; x<width; ++x )
    {
        const Float32 weight = (Float32) x / (Float32) ( width - 1 );
        Float32 r = 0.0f, g = 0.0f, b = 0.0f;
        CSkinWeightDisplay::GetHeatColour( weight, r, g, b );
        const Float32 tenth = weight * 10.0f;
        const Int32 line = (Int32) ( tenth + 0.5f );
        const Float32 off = tenth > (Float32) line ? tenth - (Float32) line : (Float32) line - tenth;
        const Float32 shade = line >= 1 && line <= 9 && off < 0.03f ? 0.35f : 1.0f;
        for ( UInt32 y=0; y<height; ++y )
        {
            UInt8* pixel = data + ( y * width + x ) * 4;
            pixel[ 0 ] = (UInt8) ( 255.0f * r * shade );
            pixel[ 1 ] = (UInt8) ( 255.0f * g * shade );
            pixel[ 2 ] = (UInt8) ( 255.0f * b * shade );
            pixel[ 3 ] = 255;
        }
    }
}

/** A lit pass that keeps colours readable in shadow: for the pictures of skin weights */
void
LightForWeights( Ogre::Pass& pass )
{GUCEF_TRACE;

    pass.setLightingEnabled( true );
    pass.setAmbient( 0.45f, 0.45f, 0.45f );
    pass.setDiffuse( 0.60f, 0.60f, 0.60f, 1.0f );
    pass.setSpecular( 0.0f, 0.0f, 0.0f, 1.0f );
    pass.setSelfIllumination( 0.18f, 0.18f, 0.18f );
}

/** Two squares by two of the greys image editors show behind transparent pixels */
void
MakeTransparencyImage( Ogre::Image& image )
{GUCEF_TRACE;

    image.create( Ogre::PF_BYTE_RGBA, 2, 2 );
    UInt8* data = image.getData();
    for ( UInt32 i=0; i<4; ++i )
    {
        const UInt8 grey = ( 0 == i || 3 == i ) ? 204 : 153;
        data[ i*4 ] = data[ i*4+1 ] = data[ i*4+2 ] = grey;
        data[ i*4+3 ] = 255;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CWorkbenchMaterials::Ensure( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() || GUCEF_NULL == Ogre::MaterialManager::getSingletonPtr() ||
         GUCEF_NULL == Ogre::TextureManager::getSingletonPtr() )
        return false;

    try
    {
        Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();

        if ( !materials.resourceExists( LinesMaterialName.STL_String() ) )
        {
            Ogre::MaterialPtr lines = materials.create( LinesMaterialName.STL_String(), Ogre::RGN_INTERNAL );
            Ogre::Pass* pass = lines->getTechnique( 0 )->getPass( 0 );
            pass->setLightingEnabled( false );
            pass->setVertexColourTracking( Ogre::TVC_DIFFUSE );
        }

        if ( !materials.resourceExists( VertexColoursMaterialName.STL_String() ) )
        {
            Ogre::MaterialPtr colours = materials.create( VertexColoursMaterialName.STL_String(), Ogre::RGN_INTERNAL );
            Ogre::Pass* pass = colours->getTechnique( 0 )->getPass( 0 );
            pass->setLightingEnabled( false );
            pass->setVertexColourTracking( Ogre::TVC_DIFFUSE );
        }

        if ( !Ogre::TextureManager::getSingleton().resourceExists( UvCheckerTextureName.STL_String() ) )
        {
            Ogre::Image image;
            MakeCheckerImage( image );
            Ogre::TextureManager::getSingleton().loadImage( UvCheckerTextureName.STL_String(), Ogre::RGN_INTERNAL, image );
        }

        if ( !materials.resourceExists( UvCheckerMaterialName.STL_String() ) )
        {
            Ogre::MaterialPtr checker = materials.create( UvCheckerMaterialName.STL_String(), Ogre::RGN_INTERNAL );
            Ogre::Pass* pass = checker->getTechnique( 0 )->getPass( 0 );
            pass->setLightingEnabled( true );
            pass->setAmbient( 1.0f, 1.0f, 1.0f );
            pass->setDiffuse( 1.0f, 1.0f, 1.0f, 1.0f );
            pass->setSpecular( 0.0f, 0.0f, 0.0f, 1.0f );
            pass->createTextureUnitState( UvCheckerTextureName.STL_String() );
        }

        if ( !Ogre::TextureManager::getSingleton().resourceExists( TransparencyCheckerTextureName.STL_String() ) )
        {
            Ogre::Image image;
            MakeTransparencyImage( image );
            Ogre::TextureManager::getSingleton().loadImage( TransparencyCheckerTextureName.STL_String(), Ogre::RGN_INTERNAL, image, Ogre::TEX_TYPE_2D, 0 );
        }

        if ( !materials.resourceExists( TransparencyCheckerMaterialName.STL_String() ) )
        {
            Ogre::MaterialPtr backdrop = materials.create( TransparencyCheckerMaterialName.STL_String(), Ogre::RGN_INTERNAL );
            Ogre::Pass* pass = backdrop->getTechnique( 0 )->getPass( 0 );
            pass->setLightingEnabled( false );
            pass->setDepthCheckEnabled( false );
            pass->setDepthWriteEnabled( false );
            pass->setCullingMode( Ogre::CULL_NONE );
            pass->setPolygonModeOverrideable( false );
            Ogre::TextureUnitState* unit = pass->createTextureUnitState( TransparencyCheckerTextureName.STL_String() );
            unit->setTextureFiltering( Ogre::TFO_NONE );
            unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_WRAP );
        }
        if ( !Ogre::TextureManager::getSingleton().resourceExists( WeightRampTextureName.STL_String() ) )
        {
            Ogre::Image image;
            MakeWeightRampImage( image );
            Ogre::TextureManager::getSingleton().loadImage( WeightRampTextureName.STL_String(), Ogre::RGN_INTERNAL, image, Ogre::TEX_TYPE_2D, 0 );
        }

        if ( !materials.resourceExists( WeightHeatMaterialName.STL_String() ) )
        {
            Ogre::MaterialPtr heat = materials.create( WeightHeatMaterialName.STL_String(), Ogre::RGN_INTERNAL );
            Ogre::Pass* pass = heat->getTechnique( 0 )->getPass( 0 );
            LightForWeights( *pass );
            Ogre::TextureUnitState* unit = pass->createTextureUnitState( WeightRampTextureName.STL_String() );
            unit->setTextureCoordSet( CSkinWeightDisplay::HeatTextureSet );
            unit->setTextureFiltering( Ogre::TFO_BILINEAR );
            unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
        }

        if ( !materials.resourceExists( DominantBoneMaterialName.STL_String() ) )
        {
            Ogre::MaterialPtr dominant = materials.create( DominantBoneMaterialName.STL_String(), Ogre::RGN_INTERNAL );
            Ogre::Pass* pass = dominant->getTechnique( 0 )->getPass( 0 );
            LightForWeights( *pass );
            pass->setVertexColourTracking( Ogre::TVC_AMBIENT | Ogre::TVC_DIFFUSE );
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchMaterials: The materials of the views cannot be made: " << e.getFullDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMaterials::Release( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() )
        return;
    try
    {
        const CORE::CString names[ 6 ] = { LinesMaterialName, UvCheckerMaterialName, VertexColoursMaterialName, TransparencyCheckerMaterialName, WeightHeatMaterialName, DominantBoneMaterialName };
        for ( UInt32 i=0; i<6; ++i )
            if ( GUCEF_NULL != Ogre::MaterialManager::getSingletonPtr() && Ogre::MaterialManager::getSingleton().resourceExists( names[ i ].STL_String() ) )
                Ogre::MaterialManager::getSingleton().remove( names[ i ].STL_String() );
        if ( GUCEF_NULL != Ogre::TextureManager::getSingletonPtr() && Ogre::TextureManager::getSingleton().resourceExists( UvCheckerTextureName.STL_String() ) )
            Ogre::TextureManager::getSingleton().remove( UvCheckerTextureName.STL_String() );
        if ( GUCEF_NULL != Ogre::TextureManager::getSingletonPtr() && Ogre::TextureManager::getSingleton().resourceExists( TransparencyCheckerTextureName.STL_String() ) )
            Ogre::TextureManager::getSingleton().remove( TransparencyCheckerTextureName.STL_String() );
        if ( GUCEF_NULL != Ogre::TextureManager::getSingletonPtr() && Ogre::TextureManager::getSingleton().resourceExists( WeightRampTextureName.STL_String() ) )
            Ogre::TextureManager::getSingleton().remove( WeightRampTextureName.STL_String() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchMaterials: The materials of the views cannot be released: " << e.getFullDescription() );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMaterials::GetScriptTextureNames( const CORE::CString& scriptText, GUCEF::set< CORE::CString >& names )
{GUCEF_TRACE;

    const char* chars = scriptText.C_String();
    const size_t size = scriptText.ByteSize() > 0 ? (size_t) scriptText.ByteSize() - 1 : 0;
    const char keyword[] = "texture";
    const size_t keywordSize = sizeof( keyword ) - 1;
    for ( size_t i=0; i+keywordSize<size; ++i )
    {
        if ( 0 != strncmp( chars + i, keyword, keywordSize ) )
            continue;
        // a word of its own: "texture_unit", "texture_alias" and the like are other words
        if ( ( i > 0 && !isspace( (unsigned char) chars[ i - 1 ] ) ) || !isspace( (unsigned char) chars[ i + keywordSize ] ) )
            continue;
        size_t start = i + keywordSize;
        while ( start < size && ( ' ' == chars[ start ] || '\t' == chars[ start ] ) )
            ++start;
        size_t end = start;
        if ( start < size && '"' == chars[ start ] )
        {
            ++start;
            end = start;
            while ( end < size && '"' != chars[ end ] && '\n' != chars[ end ] )
                ++end;
        }
        else
        {
            while ( end < size && !isspace( (unsigned char) chars[ end ] ) )
                ++end;
        }
        if ( end > start )
            names.insert( CORE::CString( chars + start, (UInt32) ( end - start ) ) );
        i = end;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
